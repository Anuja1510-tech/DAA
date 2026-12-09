import java.io.*;
import java.net.*;
import java.util.*;

public class Sender {

    public static void main(String[] args) throws Exception {

        Scanner sc = new Scanner(System.in);

        System.out.print("Enter sequence number bits (m): ");
        int m = sc.nextInt();

        if (m < 1 || m > 10) {
            System.out.println("Enter m between 1 and 10.");
            return;
        }

        int seqSpace = 1 << m;
        int windowSize = seqSpace - 1;

        System.out.println("Sequence Number Space: " + seqSpace);
        System.out.println("Valid Sequence Numbers: 0 to " + (seqSpace - 1));
        System.out.println("Window Size: " + windowSize);

        System.out.print("Enter total number of frames: ");
        int totalFrames = sc.nextInt();

        if (totalFrames <= 0) {
            System.out.println("Invalid number of frames.");
            return;
        }

        Socket socket = new Socket("localhost", 8080);

        DataInputStream in =
                new DataInputStream(socket.getInputStream());

        DataOutputStream out =
                new DataOutputStream(socket.getOutputStream());

        out.writeUTF("START:" + m + ":" + totalFrames);

        int base = 1;
        int nextFrame = 1;

        long timerStart = 0;
        final long TIMEOUT = 2000;

        System.out.println("\n--- Go-Back-N Sender ---");

        while (base <= totalFrames) {

            // Send frames while the window has space
            while (nextFrame <= totalFrames
                    && nextFrame < base + windowSize) {

                int seq = (nextFrame - 1) % seqSpace;

                System.out.println("Sending Frame " + nextFrame
                        + " [Seq: " + seq + "]");

                out.writeUTF("FRAME:" + nextFrame + ":" + seq);

                if (base == nextFrame)
                    timerStart = System.currentTimeMillis();

                nextFrame++;
            }

            // Check the timer for the oldest unacknowledged frame
            if (nextFrame > base
                    && System.currentTimeMillis() - timerStart >= TIMEOUT) {

                System.out.println("\nTimeout!");
                System.out.println("Retransmitting from Frame " + base);

                nextFrame = base;
                timerStart = System.currentTimeMillis();
                continue;
            }

            // Check whether an ACK has arrived
            if (in.available() > 0) {

                String response = in.readUTF();
                String[] parts = response.split(":");

                if (parts[0].equals("ACK")) {

                    int ackFrame = Integer.parseInt(parts[1]);

                    System.out.println("Received cumulative ACK for Frame "
                            + ackFrame);

                    if (ackFrame >= base && ackFrame < nextFrame) {

                        base = ackFrame + 1;

                        if (base < nextFrame)
                            timerStart = System.currentTimeMillis();
                    }
                }

            } else {
                Thread.sleep(10);
            }
        }

        out.writeUTF("EXIT");

        System.out.println("\nAll frames acknowledged.");
        System.out.println("Transmission completed.");

        socket.close();
        sc.close();
    }
}

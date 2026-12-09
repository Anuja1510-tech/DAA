
import java.io.*;
import java.net.*;
import java.util.Random;

public class Receiver {

    public static void main(String[] args) throws Exception {

        ServerSocket server = new ServerSocket(8080);

        System.out.println("Go-Back-N Receiver Listening...");

        Socket socket = server.accept();

        System.out.println("Sender Connected!");

        DataInputStream in =
                new DataInputStream(socket.getInputStream());

        DataOutputStream out =
                new DataOutputStream(socket.getOutputStream());

        Random rand = new Random();

        String start = in.readUTF();
        String[] settings = start.split(":");

        int m = Integer.parseInt(settings[1]);
        int totalFrames = Integer.parseInt(settings[2]);

        int seqSpace = 1 << m;
        int windowSize = seqSpace - 1;

        System.out.println("Sequence Number Bits: " + m);
        System.out.println("Sequence Number Space: " + seqSpace);
        System.out.println("Window Size: " + windowSize);
        System.out.println("Total Frames: " + totalFrames);

        int expectedFrame = 1;

        while (true) {

            String msg;

            try {
                msg = in.readUTF();
            } catch (EOFException e) {
                break;
            }

            if (msg.equals("EXIT"))
                break;

            String[] parts = msg.split(":");

            if (!parts[0].equals("FRAME"))
                continue;

            int frame = Integer.parseInt(parts[1]);
            int seq = Integer.parseInt(parts[2]);

            System.out.println("\nReceived Frame " + frame
                    + " [Seq: " + seq + "]");

            // 30% probability of frame loss
            if (rand.nextInt(100) < 30) {
                System.out.println("Frame " + frame + " lost.");
                continue;
            }

            int expectedSeq = (expectedFrame - 1) % seqSpace;

            if (frame == expectedFrame && seq == expectedSeq) {

                System.out.println("Frame accepted.");
                expectedFrame++;

            } else {

                System.out.println("Out-of-order or duplicate frame discarded.");
            }

            // Cumulative ACK for the last correctly received frame
            int ackFrame = expectedFrame - 1;

            // 30% probability of ACK loss
            if (rand.nextInt(100) < 30) {
                System.out.println("ACK for Frame "
                        + ackFrame + " lost.");
                continue;
            }

            out.writeUTF("ACK:" + ackFrame);

            System.out.println("Cumulative ACK sent for Frame "
                    + ackFrame);
        }

        System.out.println("\nReceiver finished.");

        socket.close();
        server.close();
    }
}

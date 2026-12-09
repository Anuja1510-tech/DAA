
#include<iostream>
using namespace std;

int main(){

    int bit[20], n, choice;
    int signal[20];

    cout<<"===== LINE ENCODING TECHNIQUES ====="<<endl;
    cout<<"1. UNIPOLAR"<<endl;
    cout<<"2. NRZ-L"<<endl;
    cout<<"3. NRZ-I"<<endl;
    cout<<"4. BIPOLAR AMI"<<endl;
    cout<<"5. MANCHESTER"<<endl;
    cout<<"6. DIFFERENTIAL MANCHESTER"<<endl;

    cout<<"Enter your choice: ";
    cin>>choice;

    cout<<"Enter no. of bits: ";
    cin>>n;

    cout<<"Enter bits: ";
    for(int i=0;i<n;i++)
        cin>>bit[i];

    switch(choice){

        case 1: {

            // UNIPOLAR

            for(int i=0;i<n;i++)
                signal[i]=bit[i];

            for(int i=0;i<n;i++)
                cout<<"        "<<bit[i];

            cout<<endl;
            cout<<"+V   ";

            for(int i=0;i<n;i++){
                if(signal[i]==1)
                    cout<<"________";
                else
                    cout<<"        ";

                if(i<n-1)
                    cout<<"|";
            }

            cout<<endl;
            cout<<"    ";

            for(int i=0;i<n;i++){
                for(int j=0;j<8;j++)
                    cout<<" ";

                if(i<n-1)
                    cout<<"|";
            }

            cout<<endl;
            cout<<"0V   ";

            for(int i=0;i<n;i++){
                cout<<"--------";

                if(i<n-1)
                    cout<<"|";
            }

            cout<<endl;
            cout<<"-V   ";

            for(int i=0;i<n;i++){
                cout<<"        ";

                if(i<n-1)
                    cout<<"|";
            }

            cout<<endl;
            break;
        }

        case 2: {

            // NRZ-L

            for(int i=0;i<n;i++)
                signal[i]=bit[i];

            for(int i=0;i<n;i++)
                cout<<"        "<<bit[i];

            cout<<endl;
            cout<<"+V   ";

            for(int i=0;i<n;i++){
                if(signal[i]==0)
                    cout<<"________";
                else
                    cout<<"        ";

                if(i<n-1)
                    cout<<"|";
            }

            cout<<endl;
            cout<<"     ";

            for(int i=0;i<n;i++){
                for(int j=0;j<8;j++)
                    cout<<" ";

                if(i<n-1)
                    cout<<"|";
            }

            cout<<endl;
            cout<<"0V   ";

            for(int i=0;i<n;i++){
                cout<<"--------";

                if(i<n-1)
                    cout<<"|";
            }

            cout<<endl;
            cout<<"-V   ";

            for(int i=0;i<n;i++){
                if(signal[i]==1)
                    cout<<"________";
                else
                    cout<<"        ";

                if(i<n-1)
                    cout<<"|";
            }

            cout<<endl;
            break;
        }

        case 3: {

            // NRZ-I

            int level=1;

            for(int i=0;i<n;i++){
                if(bit[i]==1)
                    level=!level;

                signal[i]=level;
            }

            for(int i=0;i<n;i++)
                cout<<"        "<<bit[i];

            cout<<endl;
            cout<<"+V   ";

            for(int i=0;i<n;i++){
                if(signal[i]==1)
                    cout<<"________";
                else
                    cout<<"        ";

                if(i<n-1)
                    cout<<"|";
            }

            cout<<endl;
            cout<<"     ";

            for(int i=0;i<n;i++){
                for(int j=0;j<8;j++)
                    cout<<" ";

                if(i<n-1)
                    cout<<"|";
            }

            cout<<endl;
            cout<<"0V   ";

            for(int i=0;i<n;i++){
                cout<<"--------";

                if(i<n-1)
                    cout<<"|";
            }

            cout<<endl;
            cout<<"-V   ";

            for(int i=0;i<n;i++){
                if(signal[i]==0)
                    cout<<"________";
                else
                    cout<<"        ";

                if(i<n-1)
                    cout<<"|";
            }

            cout<<endl;
            break;
        }

        case 4: {

            // BIPOLAR AMI

            int level=1;

            for(int i=0;i<n;i++){
                if(bit[i]==0)
                    signal[i]=0;
                else{
                    signal[i]=level;
                    level=-level;
                }
            }

            for(int i=0;i<n;i++)
                cout<<"        "<<bit[i];

            cout<<endl;
            cout<<"+V   ";

            for(int i=0;i<n;i++){
                if(signal[i]==1)
                    cout<<"________";
                else
                    cout<<"        ";

                if(i<n-1)
                    cout<<"|";
            }

            cout<<endl;
            cout<<"0V   ";

            for(int i=0;i<n;i++){
                if(signal[i]==0)
                    cout<<"________";
                else
                    cout<<"________";

                if(i<n-1)
                    cout<<"|";
            }

            cout<<endl;
            cout<<"-V   ";

            for(int i=0;i<n;i++){
                if(signal[i]==-1)
                    cout<<"________";
                else
                    cout<<"        ";

                if(i<n-1)
                    cout<<"|";
            }

            cout<<endl;
            break;
        }

        case 5: {

            // MANCHESTER

            cout<<"\nBit: ";

            for(int i=0;i<n;i++){
                cout<<"|   "<<bit[i]<<"   ";
            }

            cout<<"|"<<endl;
            cout<<"+V   ";

            for(int i=0;i<n;i++){
                cout<<"|";

                if(bit[i]==0)
                    cout<<"___|   ";
                else
                    cout<<"   |___";
            }

            cout<<"|"<<endl;
            cout<<"0V   ";

            for(int i=0;i<n;i++){
                cout<<"|---|---";
            }

            cout<<"|"<<endl;
            cout<<"-V   ";

            for(int i=0;i<n;i++){
                cout<<"|";

                if(bit[i]==0)
                    cout<<"   |___";
                else
                    cout<<"___|   ";
            }

            cout<<"|"<<endl;
            break;
        }

        case 6: {

            // DIFFERENTIAL MANCHESTER

            int curr=-1;
            int level1[20], level2[20];

            for(int i=0;i<n;i++){
                if(bit[i]==0){
                    curr=-curr;
                }

                level1[i]=curr;
                curr=-curr;
                level2[i]=curr;
            }

            cout<<"\nBit: ";

            for(int i=0;i<n;i++){
                cout<<"|   "<<bit[i]<<"   ";
            }

            cout<<"|"<<endl;
            cout<<"+V   ";

            for(int i=0;i<n;i++){
                cout<<"|";

                if(level1[i]==1 && level2[i]==-1)
                    cout<<"___|   ";
                else
                    cout<<"   |___";
            }

            cout<<"|"<<endl;
            cout<<"0V   ";

            for(int i=0;i<n;i++){
                cout<<"|---|---";
            }

            cout<<"|"<<endl;
            cout<<"-V   ";

            for(int i=0;i<n;i++){
                cout<<"|";

                if(level1[i]==-1 && level2[i]==1)
                    cout<<"___|   ";
                else
                    cout<<"   |___";
            }

            cout<<"|"<<endl;
            break;
        }

        default:
            cout<<"Invalid choice!";
    }

    return 0;
}

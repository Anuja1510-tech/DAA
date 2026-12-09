#include<iostream> 
using namespace std; 
int main(){ 
    int frame[20], poly[10], data[20], rdata[20]; 
    int n, m, error; 
    cout<<"Enter no of bits for frame: "; 
    cin>>n; 
    cout<<"Enter no of bits for polynomial generator: "; 
    cin>>m; 
    cout<<"\nEnter frame: "; 
    for(int i=0; i<n; i++){ 
        cin>>frame[i]; 
    } 
    for(int i=0; i<n; i++){ 
        data[i]=frame[i]; 
    } 
    cout<<"\nEnter generator polynomial: "; 
    for(int i=0; i<m; i++){ 
        cin>>poly[i]; 
    } 
    for(int i=n; i<n+m-1; i++){ 
        frame[i]=0; 
    } 
    for(int i=0; i<n; i++){ 
        if(frame[i]==1){ 
            for(int j=0; j<m; j++){ 
                frame[i+j]=frame[i+j]^poly[j]; 
            } 
        } 
    } 
    cout<<"\nThe CRC bit obtained is: "; 
    for(int i=n; i<n+m-1; i++){ 
        cout<<frame[i]<<" "; 
    }
    cout<<endl; 
    cout<<"\nThe sender sends: |"; 
    for(int i=0; i<n; i++){ 
        cout<<data[i]<<" "; 
        rdata[i]=data[i]; 
    } 
    cout<<"|"; 
    for(int i=n; i<n+m-1; i++){ 
        rdata[i]=frame[i]; 
        cout<<frame[i]<<" "; 
    } 
    cout<<"|"<<endl; 
    cout<<"\nEnter position to introduce error (0 for no error): "; 
    cin>>error; 
    int total=n+m-1; 
    if(error>=1 && error<=total){ 
        rdata[error-1]=rdata[error-1]^1; 
        cout<<"\nError introduced at position: "<<error; 
    } 
    int check[20]; 
    for(int i=0; i<total; i++){ 
        check[i]=rdata[i]; 
    } 
    for(int i=0; i<n; i++){ 
        if(check[i]==1){ 
            for(int j=0; j<m; j++){ 
                check[i+j]=check[i+j]^poly[j]; 
            } 
        } 
    } 
    cout<<"\n\nOn Receiver's side, received frame: "; 
    for(int i=0; i<total; i++){ 
cout<<rdata[i]<<" "; 
} 
bool found=false; 
for(int i=n; i<total; i++){ 
if(check[i]==1){ 
found=true; 
} 
} 
if(found==true) 
cout<<"\n\nError found. Data not transmitted properly."; 
else 
cout<<"\n\nNo errors. Data transmitted successfully."; 
return 0; 
} 
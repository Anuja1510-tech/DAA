#include<iostream> 
#include<cstdlib> 
#include<ctime> 
using namespace std; 
int main(){ 
    int data[20], code[30]; 
    int m=0, r=0, n, j=0; 
    cout<<"Enter no of data bits: "; 
    cin>>m; 
    cout<<"Enter data bits: "; 
    for(int i=0; i<m; i++){ 
        cin>>data[i]; 
    } 
    while((1<<r)<(m+r+1)){ 
        r++; 
    } 
    n=m+r; 
    for(int i=1; i<=n; i++) { 
        if((i & (i-1))==0){ 
            code[i]=0; 
        } 
        else{ 
            code[i]=data[j]; 
            j++; 
        } 
    } 
    for(int i=1; i<=n; i=i*2){ 
        int parity=0; 
        for(int k=1; k<=n; k++){ 
            if(k & i){ 
                parity=parity^code[k]; 
            } 
        } 
        code[i]=parity; 
    } 
 
    cout<<"\nno. of redundant bits: "<<r; 
    cout<<"\nRedundant bits:"; 
    for(int i=1; i<=n; i=i*2){ 
        cout<<"\nR"<<i<<" = "<<code[i]; 
    } 
 
    cout<<"\n\nGenerated Hamming code: "; 
    for(int i=1; i<=n; i++){ 
        cout<<code[i]; 
    } 
    srand(time(0)); 
    int choice; 
    cout<<"\n\nSimulate channel error? (1=Yes, 0=No): "; 
    cin>>choice; 
    if(choice==1){ 
        int pos=rand()%n+1; 
        code[pos]=code[pos]^1; 
 
        cout<<"Channel changed bit position: "<<pos; 
    } 
    cout<<"\nReceived Hamming code: "; 
    for(int i=1; i<=n; i++){ 
        cout<<code[i]; 
    } 
    
    int errorPos=0; 
 
    cout<<"\n\nRedundant bits at receiver:"; 
 
    for(int i=1; i<=n; i=i*2) { 
        int parity=0; 
 
        for(int k=1; k<=n; k++){ 
            if(k & i){ 
                parity=parity^code[k]; 
            } 
        } 
 
        cout<<"\nR"<<i<<" = "<<parity; 
 
        if(parity==1){ 
            errorPos+=i; 
        } 
    } 
 
    if(errorPos!=0 && errorPos<=n){ 
        cout<<"\n\nError detected at position: "<<errorPos; 
        code[errorPos]=code[errorPos]^1; 
        cout<<"\nError corrected successfully."; 
    } 
    else if(errorPos>n){ 
        cout<<"\n\nInvalid error position detected."; 
    } 
    else{ 
        cout<<"\n\nNo error detected."; 
    } 
 
    cout<<"\nCorrected Hamming code: "; 
    for(int i=1; i<=n; i++){ 
        cout<<code[i]; 
    } 
    cout<<endl; 
    return 0; 
}
#include<bits/stdc++.h>
using namespace std;

struct process{
    string name;
    process(string s){ 
    name = s;
    }
};

struct semaphore{
    int value;
    queue<process>q;
};

void sleep(process P){
    cout<<"Process "<<P.name<<" goes in Sleep Mode"<<endl;
}

void wakeUp(process P){
    cout<<"Process "<<P.name<<" Wakes Up"<<endl;
}

void Down(process P, semaphore& S){
    S.value--;
    if(S.value < 0){
        S.q.push(P);
        sleep(P);
    }
    else{
        cout << P.name << " enters critical section." << endl;
    }
}

void Signal(semaphore& S){
    S.value++;
    if(S.value <= 0){
        process P = S.q.front();
        S.q.pop();
        wakeUp(P);
        cout << P.name << " enters critical section after being woken up." << endl;
    }
    
}

int main(){
    semaphore S1;
    S1.value = 2;

    process P1("P1");
    process P2("P2");
    process P3("P3");
    process P4("P4");

    Down(P1, S1);
    Down(P2, S1);
    Down(P3, S1);
    Down(P4, S1);

    Signal(S1);
    Signal(S1);
    Signal(S1);
    Signal(S1);
    

    return 0;
}
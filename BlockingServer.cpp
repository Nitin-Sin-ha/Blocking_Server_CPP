#include <bits/stdc++.h>
#include <sys/socket.h>
#include <netinet/in.h>

using namespace std;

int main(){
    int listenSocketFd =  socket(AF_INET, SOCK_STREAM, 0);

    if(listenSocketFd < 0){
        runtime_error("socket() failed");
    }

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(8080);
    address.sin_addr.s_addr = INADDR_ANY;

    if(bind(listenSocketFd,(struct sockaddr*)&address, sizeof(address)) < 0){
        close(listenSocketFd);
        runtime_error("Bind() failed");
    } 

    int backlog = 128;

    if(listen(listenSocketFd,backlog) < 0){
        close(listenSocketFd);
        runtime_error("Listen() failed");
    }

    while(true){
        sockaddr_in clientAddr{};
        socklen_t clientAddLen = sizeof(clientAddr);

        int clientFd = accept(listenSocketFd,(struct sockaddr *)&clientAddr,&clientAddLen);

        if(clientFd < 0){
            cout<<"accept() failed"<<endl;
            continue;
        }

        while(true){
            char BUFFER[1024];

            size_t n = read(clientFd, BUFFER,1024);

            if(n < 0){
                cout<<"read failed"<<endl;
            }
            else if(n == 0){
                break;
            }else{
                write(clientFd,BUFFER,n);
            }
        }

        close(clientFd);
    }

    return 0;
}
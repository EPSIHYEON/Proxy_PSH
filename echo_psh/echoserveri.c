#include "csapp.h"

void echo(int connfd);

int main(int argc, char **argv){
    int listenfd, connfd;
    socklen_t clientlen;
    struct sockaddr_storage clientaddr;
    char client_hostname[MAXLINE], client_port[MAXLINE];

    if(argc != 2){
        fprintf(stderr, "usage: %s <port>\n", argv[0]);
        exit(0);
    }

    listenfd = Open_listenfd(argv[1]);
    while(1){ //꺼지기 전까지는 클라이언트 요청을 계속 받음
        clientlen = sizeof(struct sockaddr_storage);
        connfd = Accept(listenfd, (SA *)&clientaddr, &clientlen); //클라이언트의 연결을 기다림 (전용 연결 소켓)
        Getnameinfo((SA *)&clientaddr, clientlen, client_hostname, MAXLINE, client_port, MAXLINE, 0);
        //Getnameinfo : 소켓 구조체 -> 도메인 
        //인자설명: sockaddr 포인터 , sockadder의 실제크기, 호스트이름, 호스트이름 최대 크기, 포트번호, 포트번호 최대 크기, 동작제어
        printf("Connected to (%s, %s)\n", client_hostname, client_port);
        echo(connfd);
        Close(connfd);
    }
    exit(0);
}

void echo(int connfd){
    size_t n;
    char buf[MAXLINE];
    strcpy(buf, "HELLO");
    rio_t rio;

    Rio_readinitb(&rio, connfd);
    while((n= Rio_readlineb(&rio, buf, MAXLINE)) != 0){ //rio_readlineb 한줄당의 바이트 수를 전환 (while문을 통해 계속 호출)
        printf("server received %d bytes\n", (int)n);
        Rio_writen(connfd, buf, n); //클라이언트와 연결된 서버 소켓을 타고 클라이언트 소켓에서 buf의 내용을 전해줌 
    }
    
}
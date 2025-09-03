#include "csapp.h"

int main(int argc, char **argv){
    int clientfd;
    char *host, *port, buf[MAXLINE];
    rio_t rio;

    if(argc !=3){
        fprintf(stderr, "usage: %s <host> <port>\n", argv[0]);
        exit(0);
    }
    host = argv[1];
    port = argv[2];

    clientfd = Open_clientfd(host, port);
    Rio_readinitb(&rio, clientfd);
//fgets : 포인터, 최대 문자 수, 입력 스트림(stdin: 키보드 입력) (읽어오는 함수)
    while(Fgets(buf, MAXLINE, stdin) != NULL){
        Rio_writen(clientfd, buf, strlen(buf)); // 응답을 보냄 
        Rio_readlineb(&rio, buf, MAXLINE); // 응답을 받음 
        Fputs(buf, stdout); //써넣는 함수 (쓸 문자열, 출력스트림(문자열을 넣을 파일 stdout:표준 출력))
    }
    Close(clientfd);
    exit(0);

}
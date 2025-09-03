/*
 * adder.c - a minimal CGI program that adds two numbers together
 http://localhost:8000/cgi-bin/adder?100&200
  http://localhost:8000/cgi-bin/adder?a=100&b=200
 */
/* $begin adder */
#include "csapp.h"

int main(void)
{
  char *buf, *p;
  char arg1[MAXLINE], arg2[MAXLINE], content[MAXLINE];
  int n1 = 0, n2 = 0;

  /* Extract the two arguments */
  if ((buf = getenv("QUERY_STRING")) != NULL) //QUERY_STRING으로 받아온 값이 NULL 이 아니라면
  {
    p = strchr(buf, '&');
    *p = '\0'; //&를 \0로 바꿈
    strcpy(arg1, buf); //arg1에 &(\0) 앞부분을 넢음(buf를 넣음)
    strcpy(arg2, p + 1); // arg2에 &(\0) 뒷부분을 넣음
    n1 = atoi(strchr(arg1, '=') + 1); //=의 위치 뒤의 값을 찾음 a= 100 일때 100
    n2 = atoi(strchr(arg2, '=') + 1); //atoi = 문자열을 정수로 변환
    // n1 = atoi(arg1); 
    // n2 = atoi(arg2);
  }

  /* Make the response body */
  sprintf(content, "QUERY_STRING=%s\r\n<p>", buf);
  sprintf(content + strlen(content), "Welcome to add.com: ");
  sprintf(content + strlen(content), "THE Internet addition portal.\r\n<p>");
  sprintf(content + strlen(content), "The answer is:<input value = \"%d\" style=\"width : 40px\"> + <input value = \"%d\" style=\"width : 40px\"> = %d\r\n <p>", n1,n2, n1+n2); 
  // sprintf(content + strlen(content), "The answer is: %d + %d = %d\r\n<p>",
  //         n1, n2, n1 + n2);
  sprintf(content + strlen(content), "Thanks for visiting!\r\n");

  /* Generate the HTTP response */
  printf("Content-type: text/html\r\n");
  printf("Content-length: %d\r\n", (int)strlen(content));
  printf("\r\n");
  printf("%s", content);
  fflush(stdout);

  exit(0);
}
/* $end adder */

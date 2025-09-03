# 컴파일러 및 플래그 설정
CC = gcc
CFLAGS = -O2 -Wall -I.
# -I. 는 현재 디렉토리에서 헤더파일(csapp.h)을 찾으라는 의미입니다.
# 만약 csapp.h가 상위 폴더에 있다면 -I.. 로 사용합니다.

# 링커 플래그 설정 (서버가 스레드를 사용한다면 -lpthread가 필요)
# LDFLAGS = -lpthread

# 컴파일할 소스 파일들
CLIENT_SRC = echoclient.c csapp.c
SERVER_SRC = echoserveri.c csapp.c

# 생성할 실행 파일들
TARGETS = echoclient echoserveri

# make를 그냥 실행했을 때 기본적으로 실행될 목표
all: $(TARGETS)

# echoclient 실행 파일 생성 규칙
echoclient: echoclient.c csapp.c
	$(CC) $(CFLAGS) -o echoclient echoclient.c csapp.c

# echoserveri 실행 파일 생성 규칙
echoserveri: echoserveri.c csapp.c
	$(CC) $(CFLAGS) -o echoserveri echoserveri.c csapp.c 

# 정리 규칙
clean:
	rm -f $(TARGETS) *.o *~

# all, clean은 실제 파일이 아니므로 .PHONY로 선언
.PHONY: all clean
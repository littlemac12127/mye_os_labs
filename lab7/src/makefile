CC=gcc

tcpclient : tcpclient.c
	$(CC) tcpclient.c -o tcpclient

tcpserver : tcpserver.c
	$(CC) tcpserver.c -o tcpserver

udpclient : udpclient.c
	$(CC) udpclient.c -o udpclient

udpserver : udpserver.c
	$(CC) udpserver.c -o udpserver

all : tcpclient tcpserver udpclient udpserver

clean : 
	rm tcpclient tcpserver udpclient udpserver

tcp_demo_normal : 
	killall tcpserver
	./tcpserver 8456 &> /dev/null &
	./tcpclient "127.0.0.1" 8456
	killall tcpserver

udp_demo_normal :
	killall udpserver
	./udpserver 8457 &> /dev/null &
	./udpclient "127.0.0.1" 8457
	killall udpserver

tcp_demo_broken : 
	killall tcpserver
	./tcpserver 8456 &> /dev/null &
	./tcpclient "127.0.0.1" 8458
	killall tcpserver

udp_demo_broken :
	killall udpserver
	./udpserver 8457 &> /dev/null &
	./udpclient "127.0.0.1" 8459
	killall udpserver

tcp_demo_client_only :
	killall tcpserver
	./tcpclient "127.0.0.1" 8456

udp_demo_client_only :
	killall udpserver
	./udpclient "127.0.0.1" 8457
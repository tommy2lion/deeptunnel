#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

/* the following macro should be loader from config file */
#define LOCAL_DEEP_HOLE_PORT   0xde1e           /* extracted from 'deep' first 2 character, extract from 'hole' last 2 character */
#define STUN_PIPE_IP_ADDR      "119.91.207.58"  /* ping from stun.qq.com */ 
#define STUN_DEFAULT_PORT      3478



int main() {
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    
    // 1. bind local port
    struct sockaddr_in local;
    local.sin_family = AF_INET;
    local.sin_port = htons(LOCAL_DEEP_HOLE_PORT);
    local.sin_addr.s_addr = INADDR_ANY;
    bind(sock, (struct sockaddr*)&local, sizeof(local));

    // 2. send request to stun server
    struct sockaddr_in stun;
    stun.sin_family = AF_INET;
    stun.sin_port = htons(STUN_DEFAULT_PORT); 
    stun.sin_addr.s_addr = inet_addr(STUN_PIPE_IP_ADDR); 

    char req[] = "\x00\x01\x00\x00"; // most simple Binding Request
    sendto(sock, req, 4, 0, (struct sockaddr*)&stun, sizeof(stun));

    // 3. recv response，print public ip:port
    char buf[1024];
    struct sockaddr_in sender;
    socklen_t len = sizeof(sender);
    recvfrom(sock, buf, sizeof(buf), 0, (struct sockaddr*)&sender, &len);
    
    // 4. decode stun response,now just print ip and port
    printf("public ip: %s:%d\n", inet_ntoa(sender.sin_addr), ntohs(sender.sin_port));
    return 0;
}

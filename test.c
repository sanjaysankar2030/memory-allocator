
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <winsock2.h>
#include <ws2tcpip.h>

#define PORT "6969"
#define DEFAULT_BUFLEN 512
#define TOTAL_BUFLEN 8192

int main(void)
{
  WSADATA wsaData;

  struct addrinfo hints = {0};
  struct addrinfo *res = NULL;

  SOCKET ListenSock = INVALID_SOCKET;
  SOCKET clientSock = INVALID_SOCKET;

  char recvbuf[DEFAULT_BUFLEN];
  char fullbuf[TOTAL_BUFLEN];

  int iRes;
  int total = 0;

  /* Initialize Winsock */
  iRes = WSAStartup(MAKEWORD(2, 2), &wsaData);

  if (iRes != 0) {
    printf("WSAStartup failed: %d\n", iRes);
    return 1;
  }

  /* Configure address information */
  hints.ai_family = AF_INET;
  hints.ai_socktype = SOCK_STREAM;
  hints.ai_protocol = IPPROTO_TCP;
  hints.ai_flags = AI_PASSIVE;

  iRes = getaddrinfo(NULL, PORT, &hints, &res);

  if (iRes != 0) {
    printf("getaddrinfo failed: %d\n", iRes);
    WSACleanup();
    return 1;
  }

  /* Create listening socket */
  ListenSock = socket(
		      res->ai_family,
		      res->ai_socktype,
		      res->ai_protocol
		      );

  if (ListenSock == INVALID_SOCKET) {
    printf("socket failed: %d\n", WSAGetLastError());
    goto cleanup;
  }

  /* Bind socket */
  iRes = bind(
	      ListenSock,
	      res->ai_addr,
	      (int)res->ai_addrlen
	      );

  if (iRes == SOCKET_ERROR) {
    printf("bind failed: %d\n", WSAGetLastError());
    goto cleanup;
  }

  /* Start listening */
  iRes = listen(ListenSock, SOMAXCONN);

  if (iRes == SOCKET_ERROR) {
    printf("listen failed: %d\n", WSAGetLastError());
    goto cleanup;
  }

  printf("Listening on port %s...\n", PORT);

  /* Accept client */
  clientSock = accept(ListenSock, NULL, NULL);

  if (clientSock == INVALID_SOCKET) {
    printf("accept failed: %d\n", WSAGetLastError());
    goto cleanup;
  }

  printf("Client connected!\n");

  /* Receive data */
  while ((iRes = recv(
		      clientSock,
		      recvbuf,
		      sizeof(recvbuf),
		      0
		      )) > 0) {

    printf("Bytes received: %d\n", iRes);

    if (total + iRes >= TOTAL_BUFLEN) {
      printf("Receiving buffer capacity exceeded!\n");
      break;
    }

    memcpy(fullbuf + total, recvbuf, iRes);
    total += iRes;
  }

  if (iRes == SOCKET_ERROR) {
    printf("recv failed: %d\n", WSAGetLastError());
  }
  else if (iRes == 0) {
    printf("Connection closing...\n");
  }

  /* Terminate accumulated text */
  fullbuf[total] = '\0';

  printf("\n========== RECEIVED DATA ==========\n");
  printf("%s\n", fullbuf);
  printf("===================================\n");

 cleanup:

  if (clientSock != INVALID_SOCKET)
    closesocket(clientSock);

  if (ListenSock != INVALID_SOCKET)
    closesocket(ListenSock);

  if (res != NULL)
    freeaddrinfo(res);

  WSACleanup();

  return 0;
}

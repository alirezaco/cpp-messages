#ifndef SERVER_SETUP_HPP
#define SERVER_SETUP_HPP

#include <sys/socket.h>
#include <netinet/in.h>
#include <functional>
#include <string>

class ServerSetup
{
private:
  int tcp_server_fd;
  struct sockaddr_in tcp_address;
  int message_size = 1024;
  std::function<void(std::string)> server_func;
  void acceptTcpConnection(int maxConnection = 10);

public:
  void createTcpServer(int port, int messageSize = 1024);
  void startTcpServer(int maxConnection = 10);
  void bindServer(std::function<void(std::string)> serverFunc);
};

#endif
#include <string>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <unistd.h>
#include <exception>
#include <sys/select.h>
#include <fcntl.h>

#include "thread-pool.hpp"
#include "server-setup.hpp"
#include "logger.hpp"
#include "constants.hpp"

using namespace std;

void ServerSetup::createTcpServer(int port, int messageSize)
{
  Logger::info("Starting create tcp server...");

  tcp_server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (tcp_server_fd == -1)
  {
    Logger::error("Failed to create socket");
    throw new domain_error("Failed to create socket");
  }

  int opt = 1;

  setsockopt(tcp_server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
  tcp_address.sin_family = AF_INET;
  tcp_address.sin_addr.s_addr = INADDR_ANY;
  tcp_address.sin_port = htons(port);

  if (bind(tcp_server_fd, (struct sockaddr *)&tcp_address, sizeof(tcp_address)) == -1)
  {
    Logger::error("Failed to bind socket");
    throw new domain_error("Failed to bind socket");
  }

  message_size = messageSize;

  Logger::info("Ending create tcp server...");
}

void ServerSetup::startTcpServer(int maxConnection)
{
  if (tcp_server_fd < 0)
  {
    Logger::error("Socket not created");
    throw logic_error("Socket not created");
  }

  if (listen(tcp_server_fd, maxConnection) == -1)
  {
    Logger::error("Failed to listen on socket");
    throw domain_error("Failed to listen on socket");
  }

  Logger::info("TCP Server started ... ");

  // Set the server socket to non-blocking mode
  int flags = fcntl(tcp_server_fd, F_GETFL, 0);
  if (flags == -1)
  {
    Logger::error("Failed to get socket flags");
    throw domain_error("Failed to get socket flags");
  }

  if (fcntl(tcp_server_fd, F_SETFL, flags | O_NONBLOCK) == -1)
  {
    Logger::error("Failed to set socket to non-blocking mode");
    throw domain_error("Failed to set socket to non-blocking mode");
  }

  acceptTcpConnection();
}

void ServerSetup::acceptTcpConnection(int maxConnection)
{
  fd_set readfds;
  int max_sd = tcp_server_fd;

  ThreadPool pool(maxConnection);

  while (true)
  {
    FD_ZERO(&readfds);
    FD_SET(tcp_server_fd, &readfds);

    struct timeval timeout = {5, 0};

    // Wait for activity on the sockets
    int activity = select(max_sd + 1, &readfds, nullptr, nullptr, &timeout);

    if (activity < 0 && errno != EINTR)
    {
      Logger::error("Select error");
      throw domain_error("Select error");
    }

    // Check if there is a new connection
    if (FD_ISSET(tcp_server_fd, &readfds))
    {
      int addrlen = sizeof(tcp_address);
      int new_socket = accept(tcp_server_fd, (struct sockaddr *)&tcp_address, (socklen_t *)&addrlen);

      if (new_socket < 0)
      {
        Logger::error("Failed to accept connection");
        continue;
      }

      Logger::info("New connection accepted");

      // Handle the new connection
      char buffer[message_size] = {0};
      int valread = read(new_socket, buffer, message_size);

      if (valread > 0)
      {
        Logger::debug("Received message: " + string(buffer));

        // Use the thread pool to handle the request
        pool.enqueue(server_func, buffer);
      }
      else
      {
        Logger::error("Failed to read from socket");
      }

      close(new_socket);
    }
  }
}

void ServerSetup::bindServer(std::function<void(std::string)> serverFunc)
{
  server_func = serverFunc;

  Logger::debug("Server binded ...");
}

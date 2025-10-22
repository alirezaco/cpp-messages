#include <iostream>
#include <string>

#include "logger.hpp"
#include "server-setup.hpp"
#include "server-main.hpp"
#include "message/message.hpp"

NServer::ServerMain *app;

void initialApp()
{
  app = NServer::ServerMain::Instance();

  app->addController(new NMessage::MessageController());
}

void handleClient(std::string req)
{
  try
  {
    app->handlerRequest(req);
  }
  catch (const std::exception &e)
  {
    Logger::error(e.what());
  }
}

int main()
{
  try
  {

    initialApp();

    ServerSetup server;
    server.createTcpServer(8080);
    server.bindServer(handleClient);
    server.startTcpServer();
  }
  catch (const std::exception &e)
  {
    Logger::error(e.what());
  }

  return 0;
}
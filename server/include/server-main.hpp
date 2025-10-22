#ifndef SERVER_MAIN_HPP
#define SERVER_MAIN_HPP

#include <string>
#include <vector>
#include <map>
#include <stdexcept>
#include <singleton.hpp>

#include "server-controller.hpp"

namespace NServer
{
  class ServerMain : public SingletonBase<ServerMain>
  {
  private:
    std::map<std::string, BaseController *> controllers;

    std::vector<std::string> splitRequest(const std::string &s, std::string delimiter);
    NServer::BaseController *findController(const std::string &endPoint);

  public:
    void addController(BaseController *controller);
    void handlerRequest(const std::string &request);
  };
} // namespace NServer

#endif // SERVER_MAIN_HPP
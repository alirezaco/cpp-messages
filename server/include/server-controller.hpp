#ifndef SERVER_CONTROLLER_HPP
#define SERVER_CONTROLLER_HPP

#include <string>
#include <singleton.hpp>
#include <map>
#include <functional>

namespace NServer
{
  struct RequestBody
  {
    std::string message;
  };

  struct Request
  {
    std::string query;
    std::string url;
    std::vector<std::string> urlParts;
    RequestBody body;
  };

  class BaseController
  {
  private:
    std::string endPoint;
    std::map<std::string, std::function<void(struct RequestBody body)>> services;

  protected:
    void addService(const std::string &name, std::function<void(struct RequestBody body)> service);

  public:
    BaseController(std::string endPoint);

    void handleRequest(const struct Request &request);
    std::string getEndPoint() const;
  };
} // namespace Server

#endif
#include <string>
#include <map>
#include "logger.hpp"
#include "functional"

#include "server-controller.hpp"

void NServer::BaseController::addService(const std::string &name, std::function<void(struct RequestBody body)> service)
{
  services[name] = service;
}

NServer::BaseController::BaseController(std::string endPoint) : endPoint(endPoint)
{
  Logger::info("Controller initialized with endpoint: " + endPoint);
}

void NServer::BaseController::handleRequest(const struct Request &request)
{
  auto it = services.find(request.urlParts[1]);
  if (it != services.end())
  {
    it->second(request.body);
  }
  else
  {
    throw std::runtime_error("Service not found");
  }
}

std::string NServer::BaseController::getEndPoint() const
{
  return endPoint;
}
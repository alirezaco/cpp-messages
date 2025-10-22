#include <string>
#include <vector>
#include <map>
#include <stdexcept>

#include "server-main.hpp"
#include "singleton.hpp"

std::vector<std::string> NServer::ServerMain::splitRequest(const std::string &s, std::string delimiter)
{
  size_t pos_start = 0, pos_end, delim_len = delimiter.length();
  std::string token;
  std::vector<std::string> res;

  while ((pos_end = s.find(delimiter, pos_start)) != std::string::npos)
  {
    token = s.substr(pos_start, pos_end - pos_start);
    pos_start = pos_end + delim_len;
    res.push_back(token);
  }

  res.push_back(s.substr(pos_start));
  return res;
}

void NServer::ServerMain::addController(NServer::BaseController *controller)
{
  const std::string &endpoint = controller->getEndPoint();

  if (endpoint.empty())
  {
    throw std::runtime_error("Invalid endpoint. Endpoint cannot be empty!");
  }

  if (controllers[endpoint] != nullptr)
  {
    throw std::invalid_argument("Controller already exists!");
  }

  controllers[endpoint] = controller;
}

NServer::BaseController *NServer::ServerMain::findController(const std::string &endPoint)
{
  NServer::BaseController *controller = controllers[endPoint];

  if (controller == nullptr)
  {
    throw std::runtime_error("Invalid controller. Controller cannot be null!");
  }

  return controller;
}

void NServer::ServerMain::handlerRequest(const std::string &request)
{
  std::vector<std::string> requestParts = splitRequest(request, ".");

  if (requestParts.size() < 2)
  {
    throw std::invalid_argument("Invalid request format");
  }

  std::string url = requestParts[0];
  std::vector<std::string> urlParts = splitRequest(url, "/");
  std::string endPoint = urlParts[0];
  std::string body = requestParts[1];

  NServer::Request requestObj = {
    query : "",
    url : url,
    urlParts : urlParts,
    body : {
      message : body
    }
  };

  NServer::BaseController *controller = findController(endPoint);
  controller->handleRequest(requestObj);
}
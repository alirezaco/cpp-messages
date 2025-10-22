#include <vector>
#include <string>
#include <stdexcept>
#include <uuid/uuid.h>
#include <time.h>
#include <semaphore>
#include "message.hpp"

void NMessage::MessageController::validateMessage(std::string message)
{
  if (message.length() < 3)
  {
    throw std::invalid_argument("Message is too short");
  }
}

void NMessage::MessageController::createMessage(const struct NServer::RequestBody &body)
{
  std::string message = body.message;

  if (message.empty())
  {
    throw std::invalid_argument("Message cannot be empty");
  }

  validateMessage(message);

  // Check if the message already exists
  if (findMessageByMessage(message) != nullptr)
  {
    throw std::invalid_argument("Message already exists");
  }

  // Create a new message
  NMessage::MessageSchema newMessage;
  newMessage.created_at = clock();
  newMessage.message = message;

  char uuid[37];
  uuid_generate((unsigned char *)uuid);
  newMessage.uuid = std::string(uuid);

  newMessage.status = NMessage::INITIAL;
  newMessage.type = NMessage::TEXT;

  addMessage(newMessage);
}

void NMessage::MessageController::addMessage(MessageSchema message)
{
  sem.acquire();
  messages.push_back(message);
  sem.release();
}

std::vector<NMessage::MessageSchema *> NMessage::MessageController::findMessage(std::function<bool(const MessageSchema &)> predicate)
{
  sem.acquire();
  std::vector<MessageSchema *> result;
  for (auto msg : messages)
  {
    if (predicate(msg))
    {
      result.push_back(&msg);
    }
  }
  sem.release();

  return result;
}

NMessage::MessageSchema *NMessage::MessageController::findMessageByUUID(std::string uuid)
{
  std::vector<NMessage::MessageSchema *> messages = findMessage([uuid](const MessageSchema &msg)
                                                                { return msg.uuid == uuid; });

  if (messages.empty())
    return nullptr;
}

NMessage::MessageSchema *NMessage::MessageController::findMessageByMessage(std::string message)
{
  std::vector<NMessage::MessageSchema *> messages = findMessage([message](const MessageSchema &msg)
                                                                { return msg.message == message; });
  if (messages.empty())
    return nullptr;
}

NMessage::MessageController::MessageController() : NServer::BaseController("message")
{
  addService("create", [this](const NServer::RequestBody &request)
             {
               createMessage(request);
               return "Message created successfully"; });
}
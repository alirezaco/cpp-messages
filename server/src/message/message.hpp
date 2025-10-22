#ifndef MESSAGE_CONTROLLER_HPP
#define MESSAGE_CONTROLLER_HPP

#include <vector>
#include <string>
#include <stdexcept>
#include <uuid/uuid.h>
#include <time.h>
#include "server-controller.hpp"

namespace NMessage
{
  enum MessageStatus
  {
    INITIAL = 0,
    SENT = 1,
    DELIVERED = 2,
    READ = 3,
    ERROR = -1
  };

  enum MessageType
  {
    TEXT = 0,
    IMAGE = 1,
    VIDEO = 2,
    AUDIO = 3,
    FILE = 4
  };

  struct MessageSchema
  {
    std::string message;
    std::string sender;
    std::string receiver;
    long unsigned int created_at;
    enum MessageStatus status;
    enum MessageType type;
    std::string file_path;
    long unsigned int received_at;
    long unsigned int read_at;
    std::string uuid;
  };

  class MessageController : public NServer::BaseController
  {
  private:
    std::vector<MessageSchema> messages;
    std::binary_semaphore sem{0};

    void
    validateMessage(std::string message);
    void addMessage(MessageSchema message);

    std::vector<MessageSchema *> findMessage(std::function<bool(const MessageSchema &)> predicate);

    MessageSchema *findMessageByUUID(std::string uuid);
    MessageSchema *findMessageBySender(std::string sender) {};
    MessageSchema *findMessageByReceiver(std::string receiver) {};
    MessageSchema *findMessagesByStatus(enum MessageStatus status) {};
    MessageSchema *findMessagesByType(enum MessageType type) {};
    MessageSchema *findMessageByMessage(std::string message);

  public:
    MessageController();
    void createMessage(const struct NServer::RequestBody &body);
  };
} // namespace NMessage

#endif // MESSAGE_CONTROLLER_HPP
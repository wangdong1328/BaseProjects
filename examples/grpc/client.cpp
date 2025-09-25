#include "message.grpc.pb.h"
#include <grpcpp/grpcpp.h>

using grpc::Channel;
using grpc::ClientContext;
using grpc::Status;
using example::UserRequest;
using example::UserResponse;
using example::UserService;

class UserClient
{
public:
    explicit UserClient(const std::shared_ptr<Channel>& channel)
        : stub_(UserService::NewStub(channel))
    {
    }

    UserResponse GetUser(const std::string& user_id) const
    {
        UserRequest request;
        request.set_id(user_id);

        UserResponse response;
        ClientContext context;

        Status status = stub_->GetUser(&context, request, &response);

        if (status.ok())
        {
            return response;
        }
        std::cout << "RPC failed: " << status.error_message() << std::endl;
        return response;
    }

private:
    std::unique_ptr<UserService::Stub> stub_;
};

int main(int argc, char** argv)
{
    UserClient client(grpc::CreateChannel(
        "localhost:50051", grpc::InsecureChannelCredentials()));

    std::string user_id("123");
    UserResponse reply = client.GetUser(user_id);
    std::cout << "User received: " << reply.name() << ", Email: " << reply.email() << std::endl;

    return 0;
}
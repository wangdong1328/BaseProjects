#include "message.grpc.pb.h"
#include <grpcpp/grpcpp.h>

using grpc::Server;
using grpc::ServerBuilder;
using grpc::ServerContext;
using grpc::Status;
using example::UserRequest;
using example::UserResponse;
using example::UserService;

class UserServiceImpl final : public UserService::Service
{
    Status GetUser(ServerContext* context, const UserRequest* request,
                   UserResponse* response) override
    {
        // 实际应用中，这里会从数据库或其他数据源获取用户信息
        if (request->id() == "123")
        {
            response->set_id("123");
            response->set_name("John Doe");
            response->set_email("john@example.com");

            return Status::OK;
        }
        // 如果用户不存在，可以返回错误状态
        return Status(grpc::NOT_FOUND, "User not found");
    }
};

void RunServer()
{
    const std::string server_address("0.0.0.0:50051");
    UserServiceImpl service;

    ServerBuilder builder;
    builder.AddListeningPort(server_address, grpc::InsecureServerCredentials());
    builder.RegisterService(&service);

    const std::unique_ptr<Server> server(builder.BuildAndStart());
    std::cout << "Server listening on " << server_address << std::endl;
    server->Wait();
}

int main(int argc, char** argv)
{
    RunServer();
    return 0;
}
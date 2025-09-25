
add_executable(client grpc/client.cpp)
target_link_libraries(client PRIVATE grpc_proto_lib)

add_executable(server grpc/server.cpp)
target_link_libraries(server PRIVATE grpc_proto_lib)
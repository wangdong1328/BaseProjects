
if (CMAKE_HOST_SYSTEM_NAME STREQUAL "Windows")
    message(STATUS "Running on Windows")
    # 在这里添加针对Windows的代码或设置
    # 指定 gRPC 的 CMake 配置文件路径
    set(gRPC_DIR "D:\\Workspace\\3rd\\grpc\\lib\\cmake")
    include_directories("D:\\Workspace\\3rd\\grpc\\include")
    list(APPEND CMAKE_PREFIX_PATH ${gRPC_DIR})
else ()
    message(STATUS "Not running on Windows")
    # 在这里添加针对非Windows的代码或设置
    set(WINDOWS_LIBS "")
endif ()

# 查找Protobuf和gRPC库
find_package(Protobuf CONFIG REQUIRED)
message(STATUS "Using protobuf ${Protobuf_VERSION}")

find_package(gRPC CONFIG REQUIRED)
message(STATUS "Using gRPC ${gRPC_VERSION}")

# 获取gRPC和Protobuf的目标
set(_PROTOBUF_LIBPROTOBUF protobuf::libprotobuf)
set(_REFLECTION gRPC::grpc++_reflection)

if (CMAKE_CROSSCOMPILING)
    find_program(_PROTOBUF_PROTOC protoc)
    find_program(_GRPC_CPP_PLUGIN_EXECUTABLE grpc_cpp_plugin)
else ()
    set(_PROTOBUF_PROTOC $<TARGET_FILE:protobuf::protoc>)
    set(_GRPC_CPP_PLUGIN_EXECUTABLE $<TARGET_FILE:gRPC::grpc_cpp_plugin>)
endif ()

# 定义proto文件
set(PROTO_FILES proto/message.proto)

# 生成的源文件目录
set(GRPC_GENERATED_DIR ${CMAKE_CURRENT_BINARY_DIR}/generated)
file(MAKE_DIRECTORY ${GRPC_GENERATED_DIR}) # 确保目录存在

# 为每个proto文件生成编译规则
foreach (PROTO ${PROTO_FILES})
    # 提取proto文件的绝对路径（避免相对路径混淆）
    get_filename_component(PROTO_ABS_PATH ${PROTO_FILES} ABSOLUTE)
    # 提取proto文件所在的目录（后续给-I参数用）
    get_filename_component(PROTO_DIR ${PROTO_ABS_PATH} DIRECTORY)
    # 获取文件名（不含路径和扩展名）
    get_filename_component(PROTO_NAME ${PROTO} NAME_WE)

    # 生成的C++文件
    set(PROTO_SRCS "${GRPC_GENERATED_DIR}/${PROTO_NAME}.pb.cc")
    set(PROTO_HDRS "${GRPC_GENERATED_DIR}/${PROTO_NAME}.pb.h")
    set(GRPC_SRCS "${GRPC_GENERATED_DIR}/${PROTO_NAME}.grpc.pb.cc")
    set(GRPC_HDRS "${GRPC_GENERATED_DIR}/${PROTO_NAME}.grpc.pb.h")

    # 添加自定义命令生成源文件
    add_custom_command(
            OUTPUT "${PROTO_SRCS}" "${PROTO_HDRS}" "${GRPC_SRCS}" "${GRPC_HDRS}"
            COMMAND ${_PROTOBUF_PROTOC}
            ARGS --grpc_out "${GRPC_GENERATED_DIR}"   # 输出到GRPC_GENERATED_DIR
            --cpp_out "${GRPC_GENERATED_DIR}"         # 输出到GRPC_GENERATED_DIR
            -I "${PROTO_DIR}"   # 告诉protoc：去proto子目录找proto文件
            --plugin=protoc-gen-grpc="${_GRPC_CPP_PLUGIN_EXECUTABLE}"
            "${PROTO_ABS_PATH}"   # 用绝对路径指定输入的proto文件
            DEPENDS "${PROTO_ABS_PATH}"
            COMMENT "Generating C++ and gRPC code for ${PROTO}"
    )

    # 将生成的文件添加到列表中
    list(APPEND GRPC_GENERATED_SRCS ${PROTO_SRCS} ${GRPC_SRCS})
endforeach ()

message(STATUS "GRPC_GENERATED_SRCS ${GRPC_GENERATED_SRCS}")


# 添加生成的文件到一个库中
add_library(grpc_proto_lib ${GRPC_GENERATED_SRCS})

# 包含生成文件的目录
target_include_directories(grpc_proto_lib
        PUBLIC
        ${GRPC_GENERATED_DIR}
)

# 链接必要的库
target_link_libraries(grpc_proto_lib
        PUBLIC
        ${_REFLECTION}
        ${_GRPC_GRPCPP}
        ${_PROTOBUF_LIBPROTOBUF}
        # 最后链接系统库
        crypt32
        ws2_32
)
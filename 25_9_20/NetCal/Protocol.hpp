#pragma once
#include "Socket.hpp"
#include "InetAddr.hpp"
#include <memory>
#include <functional>
#include <json/json.h>

using namespace SocketModule;

// 序列化和反序列化
// x=10 y=20 cal=*
class Request
{
public:
    Request()
    {
    }
    // {"x"=5 "y"=10 "oper"='+'}
    bool Deserialize(const std::string &data)
    {
        Json::Reader reader;
        Json::Value root;

        bool success = reader.parse(data, root);
        if (!success)
            return false;
        _x = root["x"].asInt();
        _y = root["y"].asInt();
        _oper = root["oper"].asInt();
        return true;
    }
    std::string Serialize() const
    {
        Json::Value root;
        root["x"] = _x;
        root["y"] = _y;
        root["oper"] = _oper;
        Json::FastWriter writer;
        std::string result = writer.write(root);
        return result;
    }
    int X() const { return _x; }
    int Y() const { return _y; }
    char Oper() const { return _oper; }

    void SetRequest(int x, int y, char oper)
    {
        _x = x;
        _y = y;
        _oper = oper;
    }

    ~Request()
    {
    }

private:
    int _x;
    int _y;
    char _oper;
};

class Response
{
public:
    Response()
    {
    }
    // {"result"=5 "code"=10}
    bool Deserialize(const std::string &data)
    {
        Json::Reader reader;
        Json::Value root;
        bool success = reader.parse(data, root);
        if (!success)
            return false;
        _result = root["result"].asInt();
        _code = root["code"].asInt();
        return true;
    }
    std::string Serialize() const
    {
        Json::Value root;
        root["result"] = _result;
        root["code"] = _code;

        Json::FastWriter writer;
        std::string result = writer.write(root);
        return result;
    }
    int Result() { return _result; }
    int Code() { return _code; }

    void SetResponse(int result, int code)
    {
        _result = result;
        _code = code;
    }

    ~Response()
    {
    }

private:
    int _result; // 计算结果
    int _code;   // 信号，为0结果有效，其他情况表示出异常
};

class Protocol
{
private:
    using task_t = std::function<Response(const Request &)>;
    static const std::string sep;

public:
    Protocol()
    {
    }
    Protocol(task_t task)
        : _task(task)
    {
    }

    // 添加报头
    // 50\r\n{xxxxxx}\r\n
    void Encode(std::string &in) const
    {
        // 当前{xxxxxx}
        size_t len = in.size();
        // 头插：50\r\n
        in.insert(0, std::to_string(len) + sep);
        in.append(sep);
    }

    // 50\r\n{"x"=5 "y"=10 "oper"='+'}\r\n
    // 5
    // 50
    // 50\r
    // 50\r\n
    // 50\r\n{"x"=5 "y"=10
    // 50\r\n{"x"=5 "y"=10 "oper"='+'}\r\n
    std::string Decode(std::string &data) const
    {
        size_t pos = data.find(sep);
        // 分割符都没找到，一定不完整
        if (pos == std::string::npos)
            return "";
        // 读到分隔符，分隔符前面的一定是数字（完整一条一条地截取）
        std::string len_str = data.substr(0, pos);
        int len = std::stoi(len_str);
        // 计算出总长度
        int total = len_str.size() + 2 * sep.size() + len;
        if (data.size() < total) // 不完整，不截取
            return "";
        // 一定有一条及以上，截取，原data删除一条
        std::string result = data.substr(len_str.size() + sep.size(), len_str.size() + sep.size() + len);
        data.erase(0, total);
        return result;
    }

    void GetRequest(std::shared_ptr<Socket> sock, const InetAddr &addr) const
    {
        std::string data;
        while (true)
        {
            // 1.获取数据
            char buff[512];
            ssize_t recvn = sock->Recv(buff, sizeof(buff));
            if (recvn < 0)
            {
                LOG(LogLevel::WARNING) << "Recv error";
                continue;
            }
            else if (recvn == 0)
            {
                LOG(LogLevel::INFO) << "client: " << addr.AddrString() << " exit";
                break;
            }
            buff[recvn] = 0;
            data += buff;
            // 2.按照协议取数据（根据协议报头读数据）
            // 2.1 如果完整就取一条，不完整继续获取
            std::string ret = Decode(data);
            if (ret.size() == 0)
                continue;
            LOG(LogLevel::INFO) << "client: " << addr.AddrString() << " send " << ret;

            // std::cout << "------------------取到了一条完整数据---------------" << std::endl;
            // std::cout << ret << std::endl;
            // std::cout << "-------------------------------------------------" << std::endl;

            // 3.取到了一条完整数据，进行反序列化
            Request req;
            bool success = req.Deserialize(ret);
            if (!success)
            {
                LOG(LogLevel::WARNING) << "Deserialize error";
                continue;
            }

            // 4.数据给具体的回调业务处理
            Response resp = _task(req);
            // 5.处理完结果序列化
            std::string resultstr = resp.Serialize();

            // std::cout << "------------处理完结果序列化------------" << std::endl;
            // std::cout << resultstr << std::endl;
            // std::cout << "---------------------------------------" << std::endl;

            // 6.添加协议报头
            Encode(resultstr);

            // std::cout << "------------添加协议报头----------------" << std::endl;
            // std::cout << resultstr << std::endl;
            // std::cout << "---------------------------------------" << std::endl;

            // 7.发送回给客户端
            ssize_t sendn = sock->Send(resultstr);
            if (sendn < 0)
            {
                LOG(LogLevel::WARNING) << "Send error";
                continue;
            }
        }
    }

    void GetResponse(std::unique_ptr<Socket> &sock, std::string &data)
    {
        while (true)
        {
            // 1.读取数据
            char buff[512];
            ssize_t n = sock->Recv(buff, sizeof(buff));
            if (n < 0)
            {
                LOG(LogLevel::WARNING) << "recv error";
                continue;
            }
            else if (n == 0)
            {
                LOG(LogLevel::INFO) << "server exit, so client exit";
                exit(OK);
            }
            buff[n] = 0;
            data += buff;

            // 2.去报头，如果不够一条继续读
            std::string ret = Decode(data);
            if (ret.size() == 0)
                continue;

            // std::cout << "------------去报头--------------" << std::endl;
            // std::cout << ret << std::endl;
            // std::cout << "------------去报头--------------" << std::endl;

            // 3.反序列化
            Response resp;
            bool success = resp.Deserialize(ret);
            if (!success)
            {
                LOG(LogLevel::ERROR) << "deserialize error";
                continue;
            }
            // 4.对服务端响应的结果处理
            std::cout << "Result: " << resp.Result() << "[" << resp.Code() << "]" << std::endl;
            break;
        }
    }

    ~Protocol()
    {
    }

private:
    task_t _task;
};

const std::string Protocol::sep = "\r\n";
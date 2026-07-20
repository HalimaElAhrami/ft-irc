#ifndef CLIENT_HPP
#define CLIENT_HPP

#include  <iostream>
#include  <vector>
#include  <string>
#include  <sys/socket.h> 
#include  <sys/types.h>
#include  <poll.h>
#include  <csignal>
#include  <unistd.h>
#include  <fcntl.h>
#include  <netinet/in.h>
#include  <poll.h>
#include  <netinet/in.h>
#include <arpa/inet.h> 
#include  <string.h>
#include  <stdlib.h>
#include  <sstream>
#include  "Numeric_replies.hpp"

#include "channel.hpp"
#include <cerrno>
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

/* define_colors */
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define RESET   "\033[0m"

class Channel;
class  Client
{
    private:
        bool         _to_disconnect;
        int          _fd;
        std::string  _nickname;
        std::string  _username;
        std::string  _realname;
        std::string  _ipaddr;
        std::string  _buffer;
        bool         _authenticated;
        bool         _nick_send;
        bool         _user_send;
        bool         _able;

        bool         _invited;
        static       std::vector<std::string>  shared_nick;
    public:
        Client();
        Client(int fd);
        Client(const Client &);
        Client &operator=(const  Client &);
        ~Client();

        void set_fd(int);
        void set_adress(std::string);
        void set_nickname(std::string);
        void set_realname(std::string);
        void set_username(std::string);
        void set_buffer(std::string);
        void set_bool_able(bool);
       
        
        int         get_fd();
        std::string get_nickname();
        std::string get_realname();
        std::string get_adress();
        std::string& get_buffer();
        bool        get_authen();
        bool        get_bool_nick();
        bool        get_bool_user();
        bool        get_bool_able();
        bool        get_bool_invited();
        void        set_bool_nick(bool);
        void        set_bool_authen(bool);
        void        set_bool_username(bool);

        void        add_nick(std::string &nick)
        {
            shared_nick.push_back(nick);
        }
        std::vector<std::string> &get_shared_nick()
        {
            return shared_nick;
        }
        void  clear_buffer()
        {
            _buffer.clear();
            _buffer = "";
        }

        std::string get_username() const { return _username; }
        void set_to_disconnect(bool status);
        bool get_to_disconnect() const;
};

#endif
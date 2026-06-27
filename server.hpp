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

/* define_colors */
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define RESET   "\033[0m"

class  Client
{
    private:
        int          _fd;
        std::string  _nickname;
        std::string  _username;
        std::string  _lastname;
        std::string  _ipaddr;
        std::string  _buffer;
        bool         _authenticated;
        bool         _nick_send;
        bool         _user_send;
        bool         _able;

        bool         _invited;
    public:
        Client();
        Client(const Client &);
        Client &operator=(const  Client &);
        ~Client();

        void set_fd(int);
        void set_adress(std::string);
        void set_nickname(std::string);
        void set_lastname(std::string);
        void set_username(std::string);
        void set_buffer(std::string);
        void set_bool_able(bool);
       
        
        int         get_fd();
        std::string get_nickname();
        std::string get_lastname();
        std::string get_adress();
        std::string get_buffer();
        bool        get_authen();
        bool        get_bool_nick();
        bool        get_bool_user();
        bool        get_bool_able();
        bool        get_bool_invited();
        void        set_bool_nick(bool);
        void        set_bool_authen(bool);
        void        set_bool_username(bool);
};


class  Server  
{
    private:
        int                         Port;
        int                         ServersocketFD;
        std::string                 Password;
        static  bool                Signal;
        std::vector<Client>         clients;
        std::vector<struct pollfd>  fds;
    public:
        Server();
        int   check_args(char  **);
        void  Serverinit();
        void  Serversocket();
        void  join_newclient();
        void  receivenewdata(int);
        static void  SignalHandle(int);
        void  CloseFds();
        void  clearclients(int);
        void  check_registred(const Client &);

        
};
bool  check_authen(Client &cli,std::string command,std::string arg,std::string Password);

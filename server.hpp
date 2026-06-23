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

/* define_colors */
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define RESET   "\033[0m"

class  Client
{
    private:
        int  Fd;
        std::string  ADDR_id;
    public:
        Client(){}
        int  Get_fd()
        {
            return Fd;
        }
        std::string  get_addr()
        {
            return  ADDR_id;
        }
        void  set_fd(int FD)    
        {
            Fd = FD;
        }
        void  set_adress(std::string ADDR)
        {
            ADDR_id = ADDR;
        }
};


class  Server  
{
    private:
        int  Port;
        int  ServersocketFD;
        std::string Password;
        static  bool Signal;
        std::vector<Client> clients;
        std::vector<struct pollfd> fds;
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
};
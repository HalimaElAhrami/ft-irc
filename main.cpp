#include "server.hpp"

int  main(int ac,char **av)
{
    Server  server;
    
    if(ac != 3)
        return(server.required_args(),1);
    try
    {
        server.check_args(av);
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
        return 1;
    }
    
    std::string welcome =
        "**********************************************\n"
        "*         Welcome to IRC server              *\n"
        "**********************************************\n"
        "* Name_Server  : ELITE SERVER                *\n"
        "* Port    : choose from that range (1024 - max)\n"
        "* Version : Unknown                          *\n"
        "* Status  : online                           *\n"
        "* >Use [nc] client to connect to the server  *\n"
        "**********************************************\n";
    std::cout << GREEN << welcome << RESET << "\n";
    try
    {
        signal(SIGINT,Server::SignalHandle);
        signal(SIGQUIT,Server::SignalHandle);
        signal(SIGPIPE, SIG_IGN);
        server.Serverinit();
    }
    catch(const std::exception& e)
    {
        server.CloseFds();
        std::cerr << e.what() << '\n';
    }
    std::cout << RED << "----------THE SERVER DISCONNECTED ---------" << RESET <<  "\n";
}
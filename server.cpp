#include "server.hpp"

bool Server::Signal =  false;

Server::Server(){
    ServersocketFD = -1;
}

void  Server::clearclients(int fd)
{
    for(size_t i = 0;i <  fds.size();i++)
    {
        if(fds[i].fd == fd)
        {
            fds.erase(fds.begin() + i);
            break;
        }
    }
    for(size_t i = 0;i <  clients.size();i++)
    {
        if(clients[i].get_fd() == fd)
        {
            clients.erase(clients.begin() + i);
            break;
        }
    }
}

void  Server::SignalHandle(int  Sig)
{
    (void)Sig;
    std::cout  << YELLOW << "Signal Received!" << RESET << std::endl;
    Server::Signal =  true;
}

void  Server::CloseFds()
{
    for(size_t  i = 0;i < clients.size();i++)
    {
        std::cout  << RED << "Client :"<< clients[i].get_fd() << "Disconnected" << RESET << "\n";
        close(clients[i].get_fd());
    }
    if(ServersocketFD != -1)
    {
        // std::cout  << RED <<"Server :" << ServersocketFD << " Disconected" << RESET << "\n";
        close(ServersocketFD);
    }
}


void  Server::Serversocket()
{
    struct   sockaddr_in  socket_d;
    struct  pollfd  newpoll;

    socket_d.sin_family = AF_INET;
    socket_d.sin_port =  htons(this->Port);

    /* means  accept connection  all  of  the  interfaces*/    
    socket_d.sin_addr.s_addr = INADDR_ANY;

    ServersocketFD = socket(AF_INET,SOCK_STREAM,0);
    if(ServersocketFD == -1)
        throw  std::runtime_error("failed to create socket");
    int  tr = 1;
    if(setsockopt(ServersocketFD,SOL_SOCKET,SO_REUSEADDR,&tr,sizeof(tr)) == -1)
        throw  std::runtime_error("failed to reuse");
    int flag_op =  fcntl(ServersocketFD,F_GETFL,0);
    if(fcntl(ServersocketFD,F_SETFL,flag_op | O_NONBLOCK)== -1 || flag_op == - 1)
        throw std::runtime_error("failed to set the Flags");
    if(bind(ServersocketFD,(sockaddr *)&socket_d,sizeof(socket_d)) == -1)
        throw std::runtime_error("Failed To Bind");
    if(listen(ServersocketFD,10) == -1)
        throw  std::runtime_error("Failed to listen");
    newpoll.fd =  ServersocketFD;
    newpoll.events =  POLLIN;
    newpoll.revents = 0;
    fds.push_back(newpoll);
    
}


void  Server::Serverinit()
{
    Serversocket();
    std::cout  << GREEN << "The Server Waiting to accept connection port {" << Port << "} ["<< ServersocketFD << "]" << RESET << std::endl;

    while(Server::Signal == false)
    {
        if(poll(&fds[0],fds.size(),-1) == -1 && Server::Signal == false)
            throw  std::runtime_error("poll() Failed");
        for(size_t i = 0;i < fds.size();i++)
        {
            if(fds[i].revents && POLLIN)
            {
                if(fds[i].fd ==  ServersocketFD)
                    join_newclient();
                else
                    receivenewdata(fds[i].fd);
            }
        }
    }
    CloseFds();
}


void  Server::join_newclient()
{
    Client  newcli;
    struct  sockaddr_in  cliaddr;
    struct  pollfd   newpoll;
    socklen_t len = sizeof(cliaddr);
    int  fd_socket =  accept(ServersocketFD,(struct sockaddr *)&cliaddr,&len);
    if(fd_socket == -1)
    {
        if(errno != EAGAIN && errno !=  EWOULDBLOCK)
            throw  std::runtime_error("Error_to_accept");
    }
    int  flag_ =  fcntl(fd_socket,F_GETFL,0);
    if(flag_ == -1 || fcntl(fd_socket,F_SETFL,flag_ | O_NONBLOCK) == -1)
        throw  std::runtime_error("Error to set the Flags");
    newpoll.fd =  fd_socket;
    newpoll.events = POLLIN;
    newpoll.revents =  0;
    newcli.set_fd(fd_socket);
    newcli.set_adress(inet_ntoa(cliaddr.sin_addr));

    clients.push_back(newcli);
    fds.push_back(newpoll);

    std::cout  << "Client {" << fd_socket << "} : Connected To The Socket Only Waiting for [pass - user -nick] " <<  std::endl;

}

std::vector<std::string> splitArgs(const std::string& line)
{
    std::vector<std::string> args;
    std::istringstream ss(line);
    std::string token;

    while (ss >> token)
    {
        if (token[0] == ':')
        {
            std::string rest;
            std::getline(ss, rest);
            args.push_back(token.substr(1) + rest);
            break;
        }
        args.push_back(token);
    }
    return args;
}
void pars_commands(Client  cli,std::string  data,std::string Password)
{
    std::string  command;
    std::string  arg("");

    data.erase(data.find("\r\n"));
    std::vector<std::string> args =  splitArgs(data);
    command =  args[0];
    if(cli.get_authen() ==  false && command != "PASS" && command != "NICK"  && command != "USER")
        send(cli.get_fd(),"You need to be authentificated first send the correct password\n",64,0);
    else if(command  == "PASS")
    {
        if(args.size() != 3)
            throw std::runtime_error("Nick comes with 4 args");
        if(args[1] != Password)
            throw std::runtime_error("Password not Correct");
        cli.set_bool_authen(true);
    }
    else if(command == "USER" && cli.get_authen() == true)
    {
        if(args.size() != 5)
            throw std::runtime_error("Nick comes with 4 args");
        cli.set_username(args[1]);
        cli.set_username(args[4]);
        cli.set_bool_username(true);
    }
    else if(command == "NICK" && cli.get_authen() ==  true)
    {
        if(args.size() != 3)
            throw  std::runtime_error("NIck : Invalid Number Of Args");
        cli.set_nickname(args[1]);
        cli.set_bool_nick(true);
    }
    if(cli.get_authen() == true && cli.get_bool_nick() ==  true &&  cli.get_bool_user() ==  true)
        cli.set_bool_able(true);
    else
        send(cli.get_fd(),"Get Authenticated First",24,0);
}

Client *find_client(std::vector<Client> &customers,int _fd)
{
    for(size_t i = 0;i < customers.size();i++)
    {
        if(customers[i].get_fd() == _fd)
            return &customers[i];
    }
    return NULL;
}

void  Server::receivenewdata(int fd_socket)
{
    char  data[1024];
    memset(data,0,sizeof(data));

    ssize_t  len_bits = recv(fd_socket,data,sizeof(data),0);
    if(len_bits <=0)
    {
        if(len_bits < 0)
            throw  std::runtime_error("error happened during the receive");
        std::cout << RED << "The Client : " << fd_socket << "Disconnect" <<  RESET << "\n";
        clearclients(fd_socket);
        close(fd_socket);
        return;
    }
    data[len_bits] = '\0';
    Client  *client = find_client(clients,fd_socket);
    if(!client)
        throw std::runtime_error("Unable To Find The Client ][");
    pars_commands(*client,data,Password);
}
 

void  required_args()
{
    std::cout << BLUE <<"3 args required -> * program - port - password *" << RESET << "\n";
}


int  Server::check_args(char  **args)
{
    std::string  s(args[1]);
    std::string  a(args[2]);
  

    if(s.find_first_not_of("0123456789") != std::string::npos || a.empty())
        throw  std::runtime_error("The Port Invalid  ? Password not set");
    unsigned  long port =  std::strtoul(s.c_str(),NULL,10);
    if(port < 1024 || port  > 65535)
        throw std::runtime_error("Port out ofrange <1024 65535>");
    Port =  (unsigned int)port;
    Password = a;
    return 0;
}

void  Server::check_registred(const Client &)
{

}

int  main(int ac,char **av)
{
    Server  server;
    
    if(ac != 3)
        return(required_args(),1);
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
        server.Serverinit();
    }
    catch(const std::exception& e)
    {
        server.CloseFds();
        std::cerr << e.what() << '\n';
    }
    std::cout << RED << "----------THE SERVER DISSCONNECTED ---------" << RESET <<  "\n";
}
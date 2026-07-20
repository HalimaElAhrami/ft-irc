#ifndef SERVER_HPP
#define SERVER_HPP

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

#include "client.hpp"

/* define_colors */
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define RESET   "\033[0m"

class Channel;
class  Client;


class  Server  
{
    private:
        int                         Port;
        int                         ServersocketFD;
        std::string                 Password;
        static  bool                Signal;
        std::vector<Client*>        clients;
        std::vector<struct pollfd>  fds;
        //halima
        std::map<std::string, Channel> _channels;
        typedef void (Server::*CommandHandler)(Client&, const std::vector<std::string>&);
        std::map<std::string, CommandHandler> _commands;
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

        void  required_args();
        void check_authen_commands(Client &cli, std::string data, std::string Password);
        void process_command(Client &cli, std::vector<std::string> args, std::string Password); 
        void  handle_channels_commands(Client &client, std::vector<std::string> args);
        // halima
        // void initCommands(); 
        // void dispatchCommand(Client& client, const std::string& commandName, const std::vector<std::string>& args);
        void handleJoin(Client &client, std::vector<std::string> args);
        void handlePart(Client &client, std::vector<std::string> args);
        void handleTopic(Client &client, std::vector<std::string> args);
        void handleInvite(Client &client, std::vector<std::string> args);
        void handleKick(Client &client, std::vector<std::string> args);
        void handleMode(Client &client, std::vector<std::string> args);
        void handlePrivmsg(Client &client, std::vector<std::string> args);
        void handleQuit(Client &client, std::vector<std::string> args);
        Client* findClientByNick(std::string nick);
        void handleNames(Client &client, std::vector<std::string> args);

};

#endif
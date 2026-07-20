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
        if(clients[i]->get_fd() == fd)
        {
            delete clients[i];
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
        std::cout  << RED << "Client :"<< clients[i]->get_fd() << "Disconnected" << RESET << "\n";
        close(clients[i]->get_fd());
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



void Server::Serverinit()
{
    Serversocket();
    std::cout << GREEN << "The Server Waiting to accept connection port {" << Port << "} ["<< ServersocketFD << "]" << RESET << std::endl;

    while(Server::Signal == false)
    {
        int ret = poll(&fds[0], fds.size(), 1000); 
        
        if(ret == -1 && Server::Signal == false)
            throw std::runtime_error("poll() Failed");
            
        if (ret > 0) 
        {
            for(size_t i = 0; i < fds.size(); i++)
            {
                if(fds[i].revents & POLLIN)
                {
                    if(fds[i].fd == ServersocketFD)
                        join_newclient();
                    else if (fds[i].revents & (POLLHUP | POLLERR))
                        clearclients(fds[i].fd);
                    else
                        receivenewdata(fds[i].fd);
                }
            }
        }
        for (size_t i = 0; i < clients.size(); i++) {
            if (clients[i]->get_to_disconnect()) {
                int fd_to_close = clients[i]->get_fd();
                clearclients(fd_to_close); 
                i = -1; 
            }
        }
    }
    CloseFds();
}

void Server::join_newclient() {
    struct sockaddr_in cliaddr;
    socklen_t len = sizeof(cliaddr);
    int fd_socket = accept(ServersocketFD, (struct sockaddr *)&cliaddr, &len);
    
    if (fd_socket == -1) {
        if (errno != EAGAIN && errno != EWOULDBLOCK)
            throw std::runtime_error("Error_to_accept");
        return; 
    }

    int flag_ = fcntl(fd_socket, F_GETFL, 0);
    fcntl(fd_socket, F_SETFL, flag_ | O_NONBLOCK);

    Client *newcli = new Client(); 
    newcli->set_fd(fd_socket);
    newcli->set_adress(inet_ntoa(cliaddr.sin_addr));

    struct pollfd newpoll;
    newpoll.fd = fd_socket;
    newpoll.events = POLLIN;
    newpoll.revents = 0;

    clients.push_back(newcli); 
    fds.push_back(newpoll);

    std::cout << "Client {" << fd_socket << "} : Connected..." << std::endl;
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

std::string  &to_up(std::string &str)
{
    for(size_t i = 0;i <  str.size(); i++)
    {
        if(std::islower(str[i]))
           str[i]  = std::toupper(str[i]);
    }
    return str;
}

bool  already_in_used(Client  &cli)
{
    std::vector<std::string>  twice = cli.get_shared_nick();
    for(size_t i = 0;i < twice.size();i++)
    {
        if(cli.get_nickname() == twice[i])
            return true;
    }
    return false;
}

bool is_a_valid(const std::string& cmd)
{
    return (cmd == "PASS"    ||
            cmd == "NICK"    ||
            cmd == "USER"    ||
            cmd == "JOIN"    ||
            cmd == "PART"    ||
            cmd == "TOPIC"   ||
            cmd == "NAMES"   ||
            cmd == "LIST"    ||
            cmd == "INVITE"  ||
            cmd == "KICK"    ||
            cmd == "PRIVMSG" ||
            cmd == "NOTICE"  ||
            cmd == "PING"    ||
            cmd == "PONG"    ||
            cmd == "QUIT"    ||
            cmd == "MODE");
}

void Server::handle_channels_commands(Client &client, std::vector<std::string> args) {
    std::string cmd = to_up(args[0]);

    if (!is_a_valid(cmd)) {
        send(client.get_fd(), ERR_UNKNOWNCOMMAND, UNKNOWNCOMMAND_LEN, 0);
        return; 
    }

    if (cmd == "JOIN") this->handleJoin(client, args);
    else if (cmd == "PART") this->handlePart(client, args);
    else if (cmd == "TOPIC") this->handleTopic(client, args);
    else if (cmd == "INVITE") this->handleInvite(client, args);
    else if (cmd == "MODE") this->handleMode(client, args);
    else if (cmd == "KICK") this->handleKick(client, args);
    else if (cmd == "PRIVMSG") this->handlePrivmsg(client, args);
    else if (cmd == "QUIT") this->handleQuit(client, args);
    else if (cmd == "NAMES") this->handleNames(client, args);

}

void Server::check_authen_commands(Client &cli, std::string data, std::string Password) {
    cli.set_buffer(data);
    
    size_t n_pos = cli.get_buffer().find('\n');
    
    while (n_pos != std::string::npos) {
        std::string command = cli.get_buffer().substr(0, n_pos);
        
        if (!command.empty() && command[command.size() - 1] == '\r')
            command.erase(command.size() - 1);
            
        if (!command.empty()) {
            std::vector<std::string> args = splitArgs(command);
            if (!args.empty()) {
                process_command(cli, args, Password); 
            }
        }
        
        cli.get_buffer().erase(0, n_pos + 1);
        n_pos = cli.get_buffer().find('\n');
    }
}

void Server::process_command(Client &cli, std::vector<std::string> args, std::string Password) {
    std::string cmd = to_up(args[0]);

    if (cmd == "PING") {
        std::string pong = "PONG :" + (args.size() > 1 ? args[1] : "") + "\r\n";
        send(cli.get_fd(), pong.c_str(), pong.length(), 0);
        return;
    }

    if (cmd == "PASS" || cmd == "NICK" || cmd == "USER") {
        if (cmd == "PASS") {
            if (cli.get_authen())
                send(cli.get_fd(), V_PASS, V_PASS_LEN, 0);
            else if (args.size() != 2)
                send(cli.get_fd(), ERR_NEEDMOREPARAMS, NEEDMOREPARAMS_LEN, 0);
            else if (args[1] != Password)
                send(cli.get_fd(), ERR_PASSWDMISMATCH, PASSWDMISMATCH_LEN, 0);
            else
                cli.set_bool_authen(true); 
        }
        else if (cmd == "NICK") {
            if (cli.get_bool_nick())
                send(cli.get_fd(), V_NICK, V_NICK_LEN, 0);
            else if (args.size() != 2)
                send(cli.get_fd(), ERR_NEEDMOREPARAMS, NEEDMOREPARAMS_LEN, 0);
            else if (already_in_used(cli)) {
                send(cli.get_fd(), ERR_NICKNAMEINUSE, NICKNAMEINUSE_LEN, 0);
                return;
            } else {
                cli.set_nickname(args[1]);
                cli.set_bool_nick(true);
            }
        }
        else if (cmd == "USER") {
            if (cli.get_bool_user())
                send(cli.get_fd(), V_USER, V_USER_LEN, 0);
            else if (args.size() != 5)
                send(cli.get_fd(), ERR_NEEDMOREPARAMS, NEEDMOREPARAMS_LEN, 0);
            else {
                cli.set_username(args[1]);
                cli.set_realname(args[4]);
                cli.set_bool_username(true);
            }
        }
    } 
    else if (cli.get_authen()) { 
        handle_channels_commands(cli, args);
    } 
    else {
        send(cli.get_fd(), ERR_NOTREGISTERED, NOTREGISTERED_LEN, 0);
    }
}


Client *find_client(std::vector<Client*> &customers,int _fd)
{
    for(size_t i = 0;i < customers.size();i++)
    {
        if(customers[i]->get_fd() == _fd)
            return customers[i];
    }
    return NULL;
}


void Server::receivenewdata(int fd_socket) {
    char data[1024];
    memset(data, 0, sizeof(data));
    ssize_t len_bits = recv(fd_socket, data, sizeof(data) - 1, 0);

    if (len_bits < 0) {
        if (errno != EAGAIN && errno != EWOULDBLOCK) {
            std::cout << "Error: recv failed, closing connection." << std::endl;
            clearclients(fd_socket);
        }
        return; 
    } else if (len_bits == 0) {
        clearclients(fd_socket); 
    } else {
        data[len_bits] = '\0';
        Client *client = find_client(clients, fd_socket);
        if (client) check_authen_commands(*client, data, Password);
    }
}
 

void  Server::required_args()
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



// halima

void Server::handleJoin(Client &client, std::vector<std::string> args)
{
    if (args.size() < 2) {
        std::string err = ":server 461 " + client.get_nickname() + " JOIN :Not enough parameters\r\n";
        send(client.get_fd(), err.c_str(), err.length(), 0);
        return;
    }

    std::string channelName = args[1];
    std::string key = (args.size() > 2) ? args[2] : ""; 

    if (_channels.find(channelName) == _channels.end()) {
        Channel newChannel;
        newChannel.set_name(channelName);
        newChannel.addOperator(client.get_fd()); 
        _channels[channelName] = newChannel;
    }

    Channel &chan = _channels[channelName];

    if (chan.hasClient(client.get_fd())) {
        return; 
    }

    if (chan.isInviteOnly() && !chan.isInvited(client.get_nickname())) {
        std::string err = ":server 473 " + client.get_nickname() + " " + channelName + " :Cannot join channel (+i)\r\n";
        send(client.get_fd(), err.c_str(), err.length(), 0);
        return;
    }
    
    if (!chan.get_password().empty() && chan.get_password() != key) {
        std::string err = ":server 475 " + client.get_nickname() + " " + channelName + " :Cannot join channel (+k)\r\n";
        send(client.get_fd(), err.c_str(), err.length(), 0);
        return;
    }

    if (chan.get_userLimit() > 0 && chan.isFull()) {
        std::string err = ":server 471 " + client.get_nickname() + " " + channelName + " :Cannot join channel (+l)\r\n";
        send(client.get_fd(), err.c_str(), err.length(), 0);
        return;
    }

    if (chan.isInviteOnly())
        chan.removeInvite(client.get_nickname());

    chan.addClient(&client);
    
    std::string joinMsg = ":" + client.get_nickname() + "!" + client.get_username() + "@" + client.get_adress() + " JOIN " + channelName + "\r\n";
    send(client.get_fd(), joinMsg.c_str(), joinMsg.length(), 0);
    chan.broadcastMessage(joinMsg, -1);
    
    std::string topicMsg = ":server 332 " + client.get_nickname() + " " + channelName + " :Welcome to " + channelName + "\r\n";
    send(client.get_fd(), topicMsg.c_str(), topicMsg.length(), 0);

    std::string namesMsg = ":server 353 " + client.get_nickname() + " = " + channelName + " :" + chan.getNamesList() + "\r\n";
    send(client.get_fd(), namesMsg.c_str(), namesMsg.length(), 0);

    std::string endNames = ":server 366 " + client.get_nickname() + " " + channelName + " :End of NAMES list\r\n";
    send(client.get_fd(), endNames.c_str(), endNames.length(), 0);
}

void Server::handlePart(Client &client, std::vector<std::string> args)
{
    if (args.size() < 2) {
        // ERR_NEEDMOREPARAMS (461)
        std::string err = ":server 461 " + client.get_nickname() + " PART :Not enough parameters\r\n";
        send(client.get_fd(), err.c_str(), err.length(), 0);
        return;
    }

    std::string channelName = args[1];

    std::map<std::string, Channel>::iterator it = _channels.find(channelName);
    if (it == _channels.end()) {
        // ERR_NOSUCHCHANNEL (403)
        std::string err = ":server 403 " + client.get_nickname() + " " + channelName + " :No such channel\r\n";
        send(client.get_fd(), err.c_str(), err.length(), 0);
        return;
    }

    if (!it->second.hasClient(client.get_fd())) {
        // ERR_NOTONCHANNEL (442)
        std::string err = ":server 442 " + client.get_nickname() + " " + channelName + " :You're not on that channel\r\n";
        send(client.get_fd(), err.c_str(), err.length(), 0);
        return;
    }

    std::string partMsg = ":" + client.get_nickname() + " PART " + channelName + "\r\n";
    it->second.broadcastMessage(partMsg, -1); 

    it->second.removeClient(client.get_fd());

    if (it->second.getClients().empty()) 
        _channels.erase(it);
}

void Server::handleTopic(Client &client, std::vector<std::string> args)
{
    if (args.size() < 2) {
        // ERR_NEEDMOREPARAMS (461)
        std::string err = ":server 461 " + client.get_nickname() + " TOPIC :Not enough parameters\r\n";
        send(client.get_fd(), err.c_str(), err.length(), 0);
        return;
    }

    std::string channelName = args[1];
    std::map<std::string, Channel>::iterator it = _channels.find(channelName);

    if (it == _channels.end()) {
        // ERR_NOSUCHCHANNEL (403)
        std::string err = ":server 403 " + client.get_nickname() + " " + channelName + " :No such channel\r\n";
        send(client.get_fd(), err.c_str(), err.length(), 0);
        return;
    }

    if (!it->second.hasClient(client.get_fd())) {
        // ERR_NOTONCHANNEL (442)
        std::string err = ":server 442 " + client.get_nickname() + " " + channelName + " :You're not on that channel\r\n";
        send(client.get_fd(), err.c_str(), err.length(), 0);
        return;
    }

    if (args.size() == 2) {
        std::string topic = it->second.get_topic();
        if (topic.empty()) {
            // RPL_NOTOPIC (331)
            std::string msg = ":server 331 " + client.get_nickname() + " " + channelName + " :No topic is set\r\n";
            send(client.get_fd(), msg.c_str(), msg.length(), 0);
        } else {
            // RPL_TOPIC (332)
            std::string msg = ":server 332 " + client.get_nickname() + " " + channelName + " :" + topic + "\r\n";
            send(client.get_fd(), msg.c_str(), msg.length(), 0);
        }
        return;
    }

    if (it->second.get_topic_restricted() && !it->second.isOperator(client.get_fd())) {
        // ERR_CHANOPRIVSNEEDED (482)
        std::string err = ":server 482 " + client.get_nickname() + " " + channelName + " :You're not channel operator\r\n";
        send(client.get_fd(), err.c_str(), err.length(), 0);
        return;
    }

    it->second.set_topic(args[2]);
    std::string newTopicMsg = ":" + client.get_nickname() + " TOPIC " + channelName + " :" + args[2] + "\r\n";
    it->second.broadcastMessage(newTopicMsg, -1);
}

void Server::handleInvite(Client &client, std::vector<std::string> args)
{
    if (args.size() < 3) {
        // ERR_NEEDMOREPARAMS (461)
        std::string err = ":server 461 " + client.get_nickname() + " INVITE :Not enough parameters\r\n";
        send(client.get_fd(), err.c_str(), err.length(), 0);
        return;
    }

    std::string invitedNick = args[1];
    std::string channelName = args[2];

    std::map<std::string, Channel>::iterator it = _channels.find(channelName);
    if (it == _channels.end()) {
        // ERR_NOSUCHCHANNEL (403)
        std::string err = ":server 403 " + client.get_nickname() + " " + channelName + " :No such channel\r\n";
        send(client.get_fd(), err.c_str(), err.length(), 0);
        return;
    }

    if (!it->second.hasClient(client.get_fd())) {
        // ERR_NOTONCHANNEL (442)
        std::string err = ":server 442 " + client.get_nickname() + " " + channelName + " :You're not on that channel\r\n";
        send(client.get_fd(), err.c_str(), err.length(), 0);
        return;
    }

    if (!it->second.isOperator(client.get_fd())) {
        // ERR_CHANOPRIVSNEEDED (482)
        std::string err = ":server 482 " + client.get_nickname() + " " + channelName + " :You're not channel operator\r\n";
        send(client.get_fd(), err.c_str(), err.length(), 0);
        return;
    }

    it->second.addInvite(invitedNick);

    std::string inviteMsg = ":" + client.get_nickname() + " INVITE " + invitedNick + " " + channelName + "\r\n";
    
    Client* invitedClient = this->findClientByNick(invitedNick); 
    if (invitedClient) {
        send(invitedClient->get_fd(), inviteMsg.c_str(), inviteMsg.length(), 0);
    }

    // (RPL_INVITING - 341)
    std::string confirmMsg = ":server 341 " + client.get_nickname() + " " + invitedNick + " " + channelName + "\r\n";
    send(client.get_fd(), confirmMsg.c_str(), confirmMsg.length(), 0);
}
void Server::handleKick(Client &client, std::vector<std::string> args)
{
    if (args.size() < 3) {
        // ERR_NEEDMOREPARAMS (461)
        std::string err = ":server 461 " + client.get_nickname() + " KICK :Not enough parameters\r\n";
        send(client.get_fd(), err.c_str(), err.length(), 0);
        return;
    }

    std::string channelName = args[1];
    std::string targetNick = args[2];
    std::string reason = (args.size() > 3) ? args[3] : "No reason specified";

    std::map<std::string, Channel>::iterator it = _channels.find(channelName);
    if (it == _channels.end()) {
        std::string err = ":server 403 " + client.get_nickname() + " " + channelName + " :No such channel\r\n";
        send(client.get_fd(), err.c_str(), err.length(), 0);
        return;
    }

    if (!it->second.isOperator(client.get_fd())) {
        std::string err = ":server 482 " + client.get_nickname() + " " + channelName + " :You're not channel operator\r\n";
        send(client.get_fd(), err.c_str(), err.length(), 0);
        return;
    }

    Client* targetClient = findClientByNick(targetNick); 
    if (!targetClient || !it->second.hasClient(targetClient->get_fd())) {
        // ERR_USERNOTINCHANNEL (441)
        std::string err = ":server 441 " + client.get_nickname() + " " + targetNick + " " + channelName + " :They aren't on that channel\r\n";
        send(client.get_fd(), err.c_str(), err.length(), 0);
        return;
    }

    std::string kickMsg = ":" + client.get_nickname() + " KICK " + channelName + " " + targetNick + " :" + reason + "\r\n";
    it->second.broadcastMessage(kickMsg, -1);

    it->second.removeClient(targetClient->get_fd());
}

void Server::handleMode(Client &client, std::vector<std::string> args) 
{
    if (args.size() < 3) {
        // ERR_NEEDMOREPARAMS (461)
        return;
    }

    std::string channelName = args[1];
    std::string modeString = args[2]; 

    if (_channels.find(channelName) == _channels.end()) {
        // ERR_NOSUCHCHANNEL (403)
        return;
    }

    Channel &chan = _channels[channelName];

    if (!chan.isOperator(client.get_fd())) {
        // ERR_CHANOPRIVSNEEDED (482)
        return;
    }

  if (modeString == "+i") {
        chan.set_invite_only(true);
    } else if (modeString == "-i") {
        chan.set_invite_only(false);
    } else if (modeString == "+l" && args.size() > 3) { 
        unsigned int limit = std::atoi(args[3].c_str());
        chan.set_userLimit(limit);
    } else if (modeString == "-l") {
        chan.set_userLimit(0);
    }

    std::string confirm = ":" + client.get_nickname() + " MODE " + channelName + " " + modeString + "\r\n";
    chan.broadcastMessage(confirm, -1);
}

void Server::handlePrivmsg(Client &client, std::vector<std::string> args) 
{
    if (args.size() < 2) {
        // ERR_NORECIPIENT (411)
        send(client.get_fd(), ":server 411 * :No recipient given\r\n", 36, 0);
        return;
    }
    if (args.size() < 3) {
        // ERR_NOTEXTTOSEND (412)
        send(client.get_fd(), ":server 412 * :No text to send\r\n", 33, 0);
        return;
    }

    std::string target = args[1];
    std::string message = args[2];

    if (target[0] == '#' || target[0] == '&') {
        std::map<std::string, Channel>::iterator it = _channels.find(target);
        if (it == _channels.end()) {
            // ERR_NOSUCHCHANNEL (403)
            std::string err = ":server 403 " + client.get_nickname() + " " + target + " :No such channel\r\n";
            send(client.get_fd(), err.c_str(), err.length(), 0);
        } else if (!it->second.hasClient(client.get_fd())) {
            // ERR_CANNOTSENDTOCHAN (404)
            std::string err = ":server 404 " + client.get_nickname() + " " + target + " :Cannot send to channel\r\n";
            send(client.get_fd(), err.c_str(), err.length(), 0);
        } else {
            std::string fullMsg = ":" + client.get_nickname() + " PRIVMSG " + target + " :" + message + "\r\n";
            it->second.broadcastMessage(fullMsg, client.get_fd());
        }
    } else {
        Client* receiver = findClientByNick(target);
        if (!receiver) {
            // ERR_NOSUCHNICK (401)
            std::string err = ":server 401 " + client.get_nickname() + " " + target + " :No such nick/channel\r\n";
            send(client.get_fd(), err.c_str(), err.length(), 0);
        } else {
            std::string fullMsg = ":" + client.get_nickname() + " PRIVMSG " + target + " :" + message + "\r\n";
            send(receiver->get_fd(), fullMsg.c_str(), fullMsg.length(), 0);
        }
    }
}

Client* Server::findClientByNick(std::string nick) {
    for (size_t i = 0; i < clients.size(); i++) {
        if (clients[i]->get_nickname() == nick)
            return clients[i];
    }
    return NULL;
}

void Server::handleQuit(Client &client, std::vector<std::string> args) {
    std::string reason = (args.size() > 1) ? args[1] : "Client Quit";
    
    std::string quitMsg = ":" + client.get_nickname() + "!" + client.get_username() + "@" + client.get_adress() + " QUIT :Quit: " + reason + "\r\n";
    
    for (std::map<std::string, Channel>::iterator it = _channels.begin(); it != _channels.end(); ++it) {
        if (it->second.hasClient(client.get_fd())) {
            it->second.broadcastMessage(quitMsg, client.get_fd());
            it->second.removeClient(client.get_fd()); 
        }
    }

    std::cout << RED << "Client {" << client.get_fd() << "} disconnected." << RESET << std::endl;
    client.set_to_disconnect(true);
}

void Server::handleNames(Client &client, std::vector<std::string> args) {
    if (args.size() == 1) {
        std::string msg = ":server 353 " + client.get_nickname() + " * :";
        for (size_t i = 0; i < clients.size(); i++) {
            msg += clients[i]->get_nickname() + " ";
        }
        msg += "\r\n";
        send(client.get_fd(), msg.c_str(), msg.length(), 0);
        
        std::string end = ":server 366 " + client.get_nickname() + " * :End of NAMES list\r\n";
        send(client.get_fd(), end.c_str(), end.length(), 0);
        return;
    }

    std::string channelName = args[1];
    std::map<std::string, Channel>::iterator it = _channels.find(channelName);

    if (it != _channels.end()) {
        std::string names = it->second.getNamesList(); 
        std::string msg = ":server 353 " + client.get_nickname() + " = " + channelName + " :" + names + "\r\n";
        send(client.get_fd(), msg.c_str(), msg.length(), 0);
    }
    
    std::string end = ":server 366 " + client.get_nickname() + " " + channelName + " :End of NAMES list\r\n";
    send(client.get_fd(), end.c_str(), end.length(), 0);
}
#include "channel.hpp"
//orthodox canonical form
Channel::Channel()
{
	_name = "";
	_topic = "";
	_password = "";
	_invite_only = false;
	_moderated = false;
	_topic_restricted = false;
	_userLimit = 0;
}

Channel::Channel(const Channel &other)
{
	_name = other._name;
	_topic = other._topic;
	_password = other._password;
	_clients = other._clients;
	_operators = other._operators;
	_invitedUsers = other._invitedUsers;
	_invite_only = other._invite_only;
	_moderated = other._moderated;
	_topic_restricted = other._topic_restricted;
	_userLimit = other._userLimit;
}

Channel &Channel::operator=(const Channel &other)
{
	if (this != &other)
	{
		_name = other._name;
		_topic = other._topic;
		_password = other._password;
		_clients = other._clients;
		_operators = other._operators;
		_invitedUsers = other._invitedUsers;
		_invite_only = other._invite_only;
		_moderated = other._moderated;
		_topic_restricted = other._topic_restricted;
		_userLimit = other._userLimit;
	}
	return *this;
}

Channel::~Channel()
{
}

//setters
void Channel::set_name(const std::string& name)
{
	_name = name;
}
void Channel::set_topic(const std::string& topic)
{
	_topic = topic;
}
void Channel::set_password(const std::string& password)
{
	_password = password;
}
void Channel::set_invite_only(bool invite_only)
{
	_invite_only = invite_only;
}
void Channel::set_moderated(bool moderated)
{
	_moderated = moderated;
}
void Channel::set_topic_restricted(bool topic_restricted)
{
	_topic_restricted = topic_restricted;
}
void Channel::set_userLimit(unsigned int userLimit)
{
	_userLimit = userLimit;
}	

//getters 
std::string Channel::get_name() const
{
	return _name;
}
std::string Channel::get_topic() const
{
	return _topic;
}
std::string Channel::get_password() const
{
	return _password;
}
bool Channel::get_invite_only() const
{
	return _invite_only;
}
bool Channel::get_moderated() const
{
	return _moderated;
}
bool Channel::get_topic_restricted() const
{
	return _topic_restricted;
}
unsigned int Channel::get_userLimit() const
{
	return _userLimit;
}		

//add and remove clients
void Channel::addClient(Client* newClient)
{
	_clients[newClient->get_fd()] = newClient;
	if (_clients.size() == 1)
		_operators.push_back(newClient);
}
void Channel::removeClient(int clientFd)
{
	_clients.erase(clientFd); 
}

void Channel::broadcastMessage(const std::string& message, int excludeFd) {
    for (std::map<int, Client*>::iterator it = _clients.begin(); it != _clients.end(); ++it) {
        if (it->first != excludeFd) {
            send(it->first, message.c_str(), message.length(), 0);
        }
    }
}
//check 

bool Channel::checkPassword(const std::string& key) const
{
	return _password == key;
}
bool Channel::isFull() const {
    if (_userLimit == 0) 
		return false;
    return _clients.size() >= _userLimit;
}
bool Channel::hasClient(int clientFd) const
{
	return _clients.find(clientFd) != _clients.end();
}
bool Channel::isOperator(int clientFd) const
{
    std::vector<Client*>::const_iterator it;

    for (it = _operators.begin(); it != _operators.end(); ++it)
    {
        if ((*it)->get_fd() == clientFd) 
            return true; 
    } 
    return false; 
}
bool Channel::isInvited(const std::string& nickname) const
{
	std::vector<std::string>::const_iterator it;
	for (it = _invitedUsers.begin(); it != _invitedUsers.end(); ++it)
	{
		if (*it == nickname)
			return true;
	}
	return false;
}

//add and remove operators

void Channel::addOperator(int clientFd)
{
	if (hasClient(clientFd))
	{
		if (!isOperator(clientFd))
			_operators.push_back(_clients[clientFd]);
	}
}
void Channel::removeOperator(int clientFd)
{
	std::vector<Client*>::iterator it;
	for (it = _operators.begin(); it != _operators.end(); ++it)
	{
		if ((*it)->get_fd() == clientFd)
		{
			_operators.erase(it);
			break;
		}
	}
}

//add and remove invited users
void Channel::addInvite(const std::string& nickname)
{
	if (!isInvited(nickname))
		_invitedUsers.push_back(nickname);
}
void Channel::removeInvite(const std::string& nickname)
{
	std::vector<std::string>::iterator it;
	for (it = _invitedUsers.begin(); it != _invitedUsers.end(); ++it)
	{
		if (*it == nickname)
		{
			_invitedUsers.erase(it);
			break;
		}
	}
}
std::string Channel::getNamesList() const {
    std::string names = "";
    
    for (std::map<int, Client*>::const_iterator it = _clients.begin(); it != _clients.end(); ++it) {
        names += it->second->get_nickname();
        std::map<int, Client*>::const_iterator next = it;
        if (++next != _clients.end()) 
            names += " ";
    }
    return names;
}
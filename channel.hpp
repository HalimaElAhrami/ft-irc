#ifndef CHANNEL_HPP
#define CHANNEL_HPP



#include <string>
#include <vector>
#include <map>
#include "server.hpp"
#include "client.hpp"

class Server; 

class Client;

class Channel
{
	private:
		std::string _name;
		std::string _topic;
		std::string _password;
		std::map<int, Client*> _clients;
		std::vector<Client*> _operators;
		std::vector<std::string> _invitedUsers;
		bool _invite_only;
		bool _moderated;
		bool _topic_restricted;
		unsigned int _userLimit;
	public:
		Channel();
		Channel(const Channel &other);
		Channel &operator=(const  Channel &other);
		~Channel();

		void set_name(const std::string& name);
		void set_topic(const std::string& topic);
		void set_password(const std::string& password);
		void set_invite_only(bool invite_only);
		void set_moderated(bool moderated);
		void set_topic_restricted(bool topic_restricted);
		void set_userLimit(unsigned int userLimit);

		std::string 	get_name() const;
		std::string 	get_topic() const;
		std::string		get_password() const;
		bool			get_invite_only() const;
		bool			get_moderated() const;
		bool			get_topic_restricted() const;
		unsigned int 	get_userLimit() const;

		void addClient(Client* newClient);
		void removeClient(int clientFd);
		void broadcastMessage(const std::string& message, int excludeFd);

		bool checkPassword(const std::string& key) const;
		bool isFull() const;
		bool hasClient(int clientFd) const;
		bool isOperator(int clientFd) const;

		void addOperator(int clientFd);
		void removeOperator(int clientFd);

		void addInvite(const std::string& nickname);
		bool isInvited(const std::string& nickname) const;
		void removeInvite(const std::string& nickname);
		
		std::map<int, Client*>& getClients() { return _clients; }
		bool isInviteOnly() const { return _invite_only; }
		std::string getNamesList() const;
};

#endif
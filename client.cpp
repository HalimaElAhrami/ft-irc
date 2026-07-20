#include "client.hpp"

std::vector<std::string> Client::shared_nick;


Client::Client() : _to_disconnect(false), _nickname("Santos") , _username("mouaad") , _realname("ouhida") , _ipaddr(""), _authenticated(false) ,_nick_send(false) , _user_send(false) , _able(false) ,_invited(false)
{

}
Client::Client(int fd) : _to_disconnect(false), _fd(fd), _nickname("Santos"), _username("mouaad"), _realname("ouhida"), _ipaddr(""), _authenticated(false), _nick_send(false), _user_send(false), _able(false), _invited(false) {
}
Client::Client(const Client &ob) :    _to_disconnect(false), _fd(ob._fd), _nickname(ob._nickname) , _username(ob._username) , _realname(ob._realname) , _ipaddr(ob._realname), _authenticated(ob._authenticated) ,_nick_send(ob._nick_send) , _user_send(ob._user_send) , _able(ob._able), _invited(ob._invited)
{

}
Client &Client::operator=(const  Client &object)
{
    if(this != &object)
    {
        _fd            =    object._fd;
        _nickname      =    object._nickname;
        _username      =    object._username;
        _realname      =    object._realname;
        _ipaddr        =    object._ipaddr;
        _buffer        =    object._buffer;
        _authenticated =    object._authenticated;
        _nick_send     =    object._nick_send;
        _user_send     =    object._user_send;
        _able          =    object._able;
        _invited       =    object._invited;
    }
    return  *this;
}

 void   Client::set_fd(int f){_fd = f;}
 void   Client::set_adress(std::string adress) {_ipaddr = adress;}
 void   Client::set_nickname(std::string nick) { _nickname = nick;}
 void   Client::set_realname(std::string lastname){ _realname = lastname;}
 void   Client::set_username(std::string username){ _username = username;}
void    Client::set_buffer(std::string buffer){ _buffer += buffer; }
void    Client::set_bool_username(bool tf){_user_send = tf;}
void    Client::set_bool_able(bool tf){_able = tf;}


 void              Client::set_bool_authen(bool tf){_authenticated = tf;}
 void              Client::set_bool_nick(bool tf){_nick_send = tf;}      
 int               Client::get_fd(){ return _fd;}
 std::string       Client::get_nickname(){return _nickname;}
 std::string       Client::get_realname(){return  _realname;}
 std::string       Client::get_adress(){return  _ipaddr;}
 std::string&       Client::get_buffer(){return  _buffer;}
 bool              Client::get_authen(){return _authenticated;}
 bool              Client::get_bool_nick(){return  _nick_send;}
 bool              Client::get_bool_user(){return  _user_send;}
 bool              Client::get_bool_able(){return  _able;}
 bool              Client::get_bool_invited(){return _able;}


Client::~Client()
{
    std::cout << "The Client Destractor Called\n";
}
void Client::set_to_disconnect(bool status) {
    _to_disconnect = status;
}

bool Client::get_to_disconnect() const {
    return _to_disconnect;
}
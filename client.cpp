#include "server.hpp"


Client::Client() : _nickname("Santos") , _username("mouaad") , _lastname("ouhida") , _ipaddr(""), _authenticated(false) ,_nick_send(false) , _user_send(false) , _able(false) ,_invited(false)
{

}
Client::Client(const Client &ob) : _nickname(ob._nickname) , _username(ob._username) , _lastname(ob._lastname) , _ipaddr(ob._lastname), _authenticated(ob._authenticated) ,_nick_send(ob._nick_send) , _user_send(ob._user_send) , _able(ob._able), _invited(ob._invited)
{

}
Client &Client::operator=(const  Client &object)
{
    if(this != &object)
    {

        _nickname      =    object._nickname;
        _username      =    object._username;
        _lastname      =    object._lastname;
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
 void   Client::set_lastname(std::string lastname){ _lastname = lastname;}
 void   Client::set_username(std::string username){ _username = username;}
 void   Client::set_buffer(std::string buffer){_buffer =  buffer;}
 void   Client::set_bool_username(bool tf){_user_send = tf;}
 void   Client::set_bool_able(bool tf){_able = tf;}


 void              Client::set_bool_authen(bool tf){_authenticated = tf;}
 void              Client::set_bool_nick(bool tf){_nick_send = tf;}      
 int               Client::get_fd(){ return _fd;}
 std::string       Client::get_nickname(){return _nickname;}
 std::string       Client::get_lastname(){return  _lastname;}
 std::string       Client::get_adress(){return  _ipaddr;}
 std::string       Client::get_buffer(){return  _buffer;}
 bool              Client::get_authen(){return _authenticated;}
 bool              Client::get_bool_nick(){return  _nick_send;}
 bool              Client::get_bool_user(){return  _user_send;}
 bool              Client::get_bool_able(){return  _able;}
 bool              Client::get_bool_invited(){return _able;}


Client::~Client()
{
    std::cout << "The Client Destractor Called\n";
}

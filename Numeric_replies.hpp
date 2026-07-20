// #pragma once
#ifndef NUMERIC_REPLIES_HPP
#define NUMERIC_REPLIES_HPP
#include  <string>

# define ERR_NEEDMOREPARAMS       ("461 * :Not enough parameters\r\n")
# define ERR_ALREADYREGISTRED          ("462 * :You may not reregister\r\n")
# define ERR_PASSWDMISMATCH            ("464 * :Password incorrect\r\n")
# define ERR_NONICKNAMEGIVEN           ("431 * :No nickname given\r\n")
# define ERR_NICKNAMEINUSE             ("433 * :Nickname is already in use\r\n")
# define ERR_NOTREGISTERED             ("451 * :You have not registered\r\n")
# define V_PASS                         ("Your Already Validate The PASS\r\n")
# define V_NICK                         ("Your Already Validate The NICK\r\n")
# define V_USER                         ("Your Already Validate The USER\r\n")
# define ERR_UNKNOWNCOMMAND             ("You  Provide Unknown Command\r\n")


# define NEEDMOREPARAMS_LEN    (sizeof(ERR_NEEDMOREPARAMS) - 1)
# define ALREADYREGISTRED_LEN  (sizeof(ERR_ALREADYREGISTRED))
# define PASSWDMISMATCH_LEN    (sizeof(ERR_PASSWDMISMATCH))
# define NONICKNAMEGIVEN_LEN   (sizeof(ERR_NONICKNAMEGIVEN) - 1)
# define NICKNAMEINUSE_LEN     (sizeof(ERR_NICKNAMEINUSE) - 1)

# define NOTREGISTERED_LEN     (sizeof(ERR_NOTREGISTERED) - 1)

# define V_PASS_LEN                (sizeof(V_PASS) - 1)

# define V_NICK_LEN                (sizeof(V_NICK) - 1)

# define V_USER_LEN                (sizeof(V_USER) - 1)

# define UNKNOWNCOMMAND_LEN             (sizeof(ERR_UNKNOWNCOMMAND)- 1)

#endif
#ifndef IUSERACTIONS_H
#define IUSERACTIONS_H

#include <string>
using namespace std;

 /*Abstract Class 4: IUserActions
 Justification: Defines the minimum contract every user type must honour.
 Buyer, Seller, and Admin can all be managed uniformly through
 User* pointers for login/logout operations without knowing the role.*/
 
class IUserActions {
public:
    virtual void login() = 0;  
    virtual void logout() = 0;
    virtual void updateProfile(string) = 0;
    virtual void changePassword(string) = 0;
    virtual ~IUserActions() {}
};

#endif

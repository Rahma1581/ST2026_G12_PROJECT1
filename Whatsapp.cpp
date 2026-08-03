#include <iostream>
#include <vector>
#include <string>
#include <ctime>
using namespace std;

// ========================
//       USER CLASS
// ========================
class User
{
private:
    string username;
    string password;
    string phoneNumber;
    string status;
    string lastSeen;

public:
    User()
    {
        // TODO: Implement default constructor
    }

    User(string uname, string pwd, string phone)
    {
        // TODO: Implement parameterized constructor
    }

    string getUsername() const
    {
        // TODO: Implement getter
        return "";
    }

    string getPhoneNumber() const
    {
        // TODO: Implement getter
        return "";
    }

    string getStatus() const
    {
        // TODO: Implement getter
        return "";
    }

    string getLastSeen() const
    {
        // TODO: Implement getter
        return "";
    }

    void setStatus(string newStatus)
    {
        // TODO: Implement setter
    }

    void setPhoneNumber(string phone)
    {
        // TODO: Implement setter
    }

    void updateLastSeen()
    {
        // TODO: Implement last seen update
    }

    bool checkPassword(string pwd) const
    {
        // TODO: Implement password check
        return false;
    }

    void changePassword(string newPwd)
    {
        // TODO: Implement password change
    }
};

// ========================
//      MESSAGE CLASS
// ========================
class Message
{
private:
    string sender;
    string content;
    string timestamp;
    string status;
    Message *replyTo;

public:
    Message()
    {
        // TODO: Implement default constructor
    }

    Message(string sndr, string cntnt)
    {
        // TODO: Implement parameterized constructor
    }

    string getContent() const
    {
        // TODO: Implement getter
        return "";
    }

    string getSender() const
    {
        // TODO: Implement getter
        return "";
    }

    string getTimestamp() const
    {
        // TODO: Implement getter
        return "";
    }

    string getStatus() const
    {
        // TODO: Implement getter
        return "";
    }

    Message *getReplyTo() const
    {
        // TODO: Implement getter
        return nullptr;
    }

    void setStatus(string newStatus)
    {
        // TODO: Implement setter
    }

    void setReplyTo(Message *msg)
    {
        // TODO: Implement setter
    }

    void updateTimestamp()
    {
        // TODO: Implement timestamp update
    }

    void display() const
    {
        // TODO: Implement message display
    }

    void addEmoji(string emojiCode)
    {
        // TODO: Implement emoji support
    }
};

// ========================
//       CHAT CLASS (BASE)
// ========================
class Chat
{
protected:
    vector<string> participants;
    vector<Message> messages;
    string chatName;

public:
    Chat()
    {
        // TODO: Implement default constructor
    }

    Chat(vector<string> users, string name)
    {
        // TODO: Implement parameterized constructor
    }

    void addMessage(const Message &msg)
    {
        // TODO: Implement message addition
    }

    bool deleteMessage(int index, const string &username)
    {
        // TODO: Implement message deletion
        return false;
    }

    virtual void displayChat() const
    {
        // TODO: Implement chat display
    }

    vector<Message> searchMessages(string keyword) const
    {
        // TODO: Implement message search
        return {};
    }

    void exportToFile(const string &filename) const
    {
        // TODO: Implement export to file
    }
};

// ========================
//     PRIVATE CHAT CLASS
// ========================
class PrivateChat : public Chat
{
private:
    string user1;
    string user2;

public:
    PrivateChat(string u1, string u2)
    {
        // TODO: Implement constructor
    }

    void displayChat() const override
    {
        // TODO: Implement private chat display
    }

    void showTypingIndicator(const string &username) const
    {
        // TODO: Implement typing indicator
    }
};

// ========================
//      GROUP CHAT CLASS
// ========================
class GroupChat : public Chat
{
private:
    vector<string> admins;
    string description;

public:
    GroupChat(vector<string> users, string name, string creator)
    {
        // TODO: Implement constructor
    }

    void addAdmin(string newAdmin)
    {
        // TODO: Implement add admin
    }

    bool removeParticipant(const string &admin, const string &userToRemove)
    {
        // TODO: Implement remove participant
        return false;
    }

    bool isAdmin(string username) const
    {
        // TODO: Implement admin check
        return false;
    }

    bool isParticipant(string username) const
    {
        // TODO: Implement participant check
        return false;
    }

    void setDescription(string desc)
    {
        // TODO: Implement set description
    }

    void displayChat() const override
    {
        // TODO: Implement group chat display
    }

    void sendJoinRequest(const string &username)
    {
        // TODO: Implement join request
    }
};

// ========================
//    WHATSAPP APP CLASS
// ========================
class WhatsApp
{
private:
    vector<User> users;
    vector<Chat *> chats;
    int currentUserIndex;
    
    int findUserIndex(string username) const {
        for (int i = 0; i < static_cast<int>(users.size()); i++) {
            if (users[i].getUsername() == username) {
                return i;
            }
        }

        return -1;
    }
    
    bool isLoggedIn() const {
        return currentUserIndex >= 0 &&
               currentUserIndex < static_cast<int>(users.size());
    }
    
    string getCurrentUsername() const {
        if (!isLoggedIn()) {
            return "";
        }

        return users[currentUserIndex].getUsername();
    }

public:
    WhatsApp() : currentUserIndex(-1) {}
    
    void signUp() {
        string username;
        string password;
        string phoneNumber;

        cout << "\nEnter username: ";
        cin >> username;

        if (findUserIndex(username) != -1) {
            cout << "Username already exists.\n";
            return;
        }

        cout << "Enter password: ";
        cin >> password;

        cout << "Enter phone number: ";
        cin >> phoneNumber;

        if (password.empty() || phoneNumber.empty()) {
            cout << "Password and phone number cannot be empty.\n";
            return;
        }

        users.emplace_back(username, password, phoneNumber);
        cout << "Account created successfully.\n";
    }
    
    void login() {
        string username;
        string password;

        cout << "\nEnter username: ";
        cin >> username;

        int userIndex = findUserIndex(username);

        if (userIndex == -1) {
            cout << "Username not found.\n";
            return;
        }

        cout << "Enter password: ";
        cin >> password;

        if (!users[userIndex].checkPassword(password)) {
            cout << "Incorrect password.\n";
            return;
        }

        currentUserIndex = userIndex;
        users[currentUserIndex].updateLastSeen();

        cout << "Login successful. Welcome, "
             << getCurrentUsername() << ".\n";
    }

    void startPrivateChat()
    {
        string targetUser;
        cout << "Enter the name of the person you want to chat with: ";
        cin >> targetUser;

        if (findUserIndex(targetUser) == -1)
        {
            cout << "Error: " << targetUser << " not founud!";
            return;
        }

        string currentUser = getCurrentUsername();
        if (currentUser == targetUser)
        {
            cout << "Error: You can not start a chat with yourself.";
            return;
        }

        Chat *newChat = new PrivateChat(currentUser, targetUser);
        chats.push_back(newChat);

        cout << "Private chat started successfully with " << targetUser << ".";
    }

    void createGroup()
    {
        string groupName;
        cout << "Enter group name: ";
        cin.ignore();
        getline(cin, groupName);

        if (groupName.empty())
        {
            cout << "Error: Group name can not be empty!";
            return;
        }

        vector<string> groupParticipants;
        string currentUser = getCurrentUsername();
        groupParticipants.push_back(currentUser);

        cout << "Enter participant usernames one by one (Please type 'done' to finish): \n";
        while (true)
        {
            string participantName;
            cin >> participantName;

            if (participantName == "done")
            {
                break;
            }

            if (participantName == getCurrentUsername())
            {
                cout << "You are already in the group as the creator.\n";
                continue;
            }

            if (findUserIndex(participantName) != -1)
            {
                groupParticipants.push_back(participantName);
                cout << "' " << participantName << " ' has been added to the group.\n";
            }
            else
            {
                cout << "Error: ' " << participantName << " ' not found! Try again.\n";
            }
        }

        if (groupParticipants.size() < 2)
        {
            cout << "Error: A group requires at least 2 participants\n";
            return;
        }

        Chat *newGroup = new GroupChat(groupParticipants, groupName, currentUser);
        chats.push_back(newGroup);

        cout << "Group ' " << groupName << " ' created successfully.\n";
    }

    void viewChats() const
    {
        if (chats.empty())
        {
            cout << "No active chats found in the system.\n";
            return;
        }

        string currentUser = getCurrentUsername();
        bool isFound = false;

        cout << "\n=== Your Chats ===\n";

        for (size_t i = 0; i < chats.size(); i++)
        {
            bool inChat = false;

            GroupChat *group = dynamic_cast<GroupChat *>(chats[i]);
            if (group != NULL)
            {
                if (group->isParticipant(currentUser))
                {
                    inChat = true;
                }
            }
            else
            {
                PrivateChat *priv = dynamic_cast<PrivateChat *>(chats[i]);
                if (priv != NULL)
                {
                    for (size_t j = 0; j < priv->participants.size(); j++)
                    {
                        if (priv->participants[j] == currentUser)
                        {
                            inChat = true;
                            break;
                        }
                    }
                }
            }

            if (inChat)
            {
                cout << "Chat ID [" << i << "]:\n";
                chats[i]->displayChat();
                cout << "------------------------\n";
                isFound = true;
            }
        }

        if (!isFound)
        {
            cout << "You are not a participant in any chats yet.\n";
        }
    }

    void logout()
    {
        if (currentUserIndex != -1)
        {
            users[currentUserIndex].updateLastSeen();
            currentUserIndex = -1;

            cout << "Logged out successfully.\n";
        }
        else
        {
            cout << "Error: You are already logged out.\n";
        }
    }

    void run()
    {
        while (true)
        {
            if (!isLoggedIn())
            {
                cout << "\n1. Login\n2. Sign Up\n3. Exit\nChoice: ";
                int choice;
                cin >> choice;

                if (choice == 1)
                    login();
                else if (choice == 2)
                    signUp();
                else if (choice == 3)
                    break;
            }
            else
            {
                cout << "\n1. Start Private Chat\n2. Create Group\n3. View Chats\n4. Logout\nChoice: ";
                int choice;
                cin >> choice;

                if (choice == 1)
                    startPrivateChat();
                else if (choice == 2)
                    createGroup();
                else if (choice == 3)
                    viewChats();
                else if (choice == 4)
                    logout();
            }
        }
    }
};

// ========================
//          MAIN
// ========================
int main()
{
    WhatsApp whatsapp;
    whatsapp.run();
    return 0;
}

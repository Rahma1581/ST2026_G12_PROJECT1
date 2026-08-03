#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include<fstream>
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
        username = "";
        password = "";
        phoneNumber = "";
        status = "offline";
        lastSeen = "";

    }

    User(string uname, string pwd, string phone) {
        // TODO: Implement parameterized constructor
       username = uname ;
       password = pwd ; 
       phoneNumber = phone ;
       status = "offline";
       updateLastSeen();
    }

    string getUsername() const {
        // TODO: Implement getter
        return username;
    }

    string getPhoneNumber() const {
        // TODO: Implement getter
        return phoneNumber;
    }

    string getStatus() const {
        // TODO: Implement getter
        return status;
    }

    string getLastSeen() const {
        // TODO: Implement getter
        return lastSeen;
    }

    void setStatus(string newStatus) {
        // TODO: Implement setter
        status = newStatus;
    }

    void setPhoneNumber(string phone) {
        // TODO: Implement setter
        phoneNumber = phone;
    }

    void updateLastSeen() {
        // TODO: Implement last seen update
         time_t timestamp;
         time(&timestamp);                       // fill timestamp with current calendar time
         struct tm *timeInfo = localtime(&timestamp); // localtime takes time_t*
         char buffer[80];
         strftime(buffer , sizeof(buffer) , "%H:%M", timeInfo );
         lastSeen = buffer ; //assign the formated string 

    }

    bool checkPassword(string pwd) const {
        // TODO: Implement password check
        return pwd == password ;
          
       
    }

    void changePassword(string newPwd) {
        // TODO: Implement password change
        password = newPwd ;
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
    Message* replyTo;

public:
    Message()
    {
        // TODO: Implement default constructor
        sender = "";
        content = "";
        timestamp = "";
        status = "Unsent";
        replyTo = nullptr;
    }

    Message(string sndr, string cntnt) {
        // TODO: Implement parameterized constructor
        sender = sndr ;
        content = cntnt;
        status = "Sent";
        replyTo = nullptr;
        updateTimestamp();
    
    }

    string getContent() const {
        // TODO: Implement getter
        return content ;
    }

    string getSender() const {
        // TODO: Implement getter
        return sender;
    }

    string getTimestamp() const {
        // TODO: Implement getter
        return timestamp;
    }

    string getStatus() const {
        // TODO: Implement getter
        return status;
    }

    Message* getReplyTo() const {
        // TODO: Implement getter
        return replyTo;
    }

    void setStatus(string newStatus) {
        // TODO: Implement setter
        status = newStatus;
    }

    void setReplyTo(Message* msg) {
        // TODO: Implement setter
        replyTo = msg ;
    }

    void updateTimestamp() {
        // TODO: Implement timestamp update
        time_t Stimestamp;
        time(&Stimestamp);    
        char buffer[80];
        struct tm* timeInfo = localtime(&Stimestamp); 
        strftime(buffer, sizeof(buffer), "%H:%M" , timeInfo);
        timestamp = buffer ;
    }

    void display() const {
        // TODO: Implement message display
        cout << "\n------------------------------------------------\n";
        cout << "sender: " << sender << endl;
        cout << "content: " << content <<endl;
        cout << "status: " << status <<endl;
        cout << "TimeStamp: " << timestamp << endl;
        if(replyTo != nullptr){
            cout <<"reply to: " << replyTo ->getSender() << 
            " -> " << replyTo ->getContent() << endl;

        }
        
            cout << "message: " << content << endl;
            cout << "\n----------------------------------------------\n";
    }

    void addEmoji(string emojiCode) {
        // TODO: Implement emoji support
        if(emojiCode == ":)"){
           content += " 😊";
        }

        else if(emojiCode == ":("){
            content += " 😞";
        }

        else if(emojiCode == ":D"){
            content += " 😃";
        }

        else if(emojiCode == "<3"){
            content += " ❤";
        }

        else if(emojiCode == "thumbsUp"){
            content += " 👍";
        }

        else
        cout << "invalid emoji\n" ;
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
    Chat() {
        chatName = "";

    }

    Chat(vector<string> users, string name) {
        participants = users;
        chatName = name;
    }

    void addMessage(const Message& msg) {
        messages.push_back(msg);
    }

    bool deleteMessage(int index, const string& username) {
        if (index < 0 || index >= messages.size()) {
            return false;
        }

        if (messages[index].getSender() == username) {
            messages.erase(messages.begin() + index);
            return true;
        }
        return false;
    }

    virtual void displayChat() const {
        for (const auto& msg : messages) {
            msg.display();
        }
    }

    vector<Message> searchMessages(string keyword) const {
        vector<Message> results;
        for (const auto& msg : messages) {
            if (msg.getContent().find(keyword) != string::npos) {
                results.push_back(msg);
            }
        }
        return results;
    }

    void exportToFile(const string& filename) const {
        ofstream outFile(filename);
        if (!outFile.is_open()) return;

        outFile << "Chat: " << chatName << "\n";
        for (const auto& msg : messages) {
            outFile << msg.getSender() << ": " << msg.getContent() << "\n";
        }
        outFile.close();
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
    PrivateChat(string u1, string u2) {
        user1 = u1;
        user2 = u2;

        participants.push_back(u1);
        participants.push_back(u2);

        chatName = "Chat between " + u1 + " and " + u2;
    }

    void displayChat() const override {
        cout << "\n===== " << chatName << " =====" << endl;

        for (const auto& msg : messages) {
            msg.display();
        }
    }

    void showTypingIndicator(const string& username) const {
        cout << username << " is typing..." << endl;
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

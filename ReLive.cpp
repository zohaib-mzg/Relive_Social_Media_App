#include <ctime>
#include <iostream>
#include <string>
using namespace std;

class Date {
   int hrs, min;
   int d, m, y;

public:
   Date() : hrs(0), min(0), d(0), m(0), y(0) {}
   Date(int hrs, int min, int d, int m, int y) {
       this->hrs = hrs;
       this->min = min;
       this->d = d;
       this->m = m;
       this->y = y;
   }
   // Setters:
   void setHrs(int h) { hrs = h; }
   void setMin(int m) { min = m; }
   void setDay(int d) { this->d = d; }
   void setMon(int m) { this->m = m; }
   void setYear(int y) { this->y = y; }
   // Getters
   int getHrs() { return hrs; }
   int getMin() { return min; }
   int getDay() { return this->d; }
   int getMon() { return this->m; }
   int getYear() { return this->y; }

   ~Date() {}
};

class Comment {
   string UserName;
   string text;

public:
   Comment() : UserName(""), text("") {}
   Comment(string UserName, string text) {
       this->UserName = UserName;
       this->text = text;
   }
   string getUserName() const { return UserName; }
   string getText() const { return text; }
   void displayComments() {
       cout << "\t|\t" << UserName << ": \"" << text << "\"";
   }
   ~Comment() {}
};

class Activity {
   string type;  // like "is feeling"
   string value; // like "excited"

public:
   Activity() : type(""), value("") {}
   Activity(string t, string v) : type(t), value(v) {}

   // Getters
   string getType() const { return type; }
   string getValue() const { return value; }

   ~Activity() {}
};

class Post {
   int ID;
   string text;
   int likerID[10] = { 0 }; // Likers (Max 10)
   int noLikes;
   Comment** comments;
   int noComments;
   tm t; // Date Time
   Date date;
   Activity* activity;
   Post* originalPost = nullptr; // pointer to the original post
   int yearsAgo = 0;

public:
   Post() : activity(nullptr), noComments(0), noLikes(0) {
       comments = new Comment * [1];
       comments[0] = new Comment[10];
       for (int i = 0; i < 10; i++)
           comments[0][i] = Comment();
   }
   Post(int ID, string text, tm t, Date d)
       : ID(ID), text(text), t(t), date(d), activity(nullptr) {
       this->ID = ID;
       this->text = text;
       this->noLikes = 0; // Posts have no likes when created!!
       this->t = t;
       this->date = d;
       comments = new Comment * [1];
       for (int i = 0; i < 1; i++) {
           comments[i] = new Comment[10];
       }
       for (int i = 0; i < 10; i++) // Posts have no comments when created!!
           this->comments[0][i] = Comment();
       noComments = 0;
   }

   Post(const Post& other)
       : ID(other.ID), text(other.text), noLikes(other.noLikes),
       noComments(other.noComments), t(other.t), date(other.date),
       yearsAgo(other.yearsAgo), originalPost(other.originalPost) {
       // Copy likerIDs
       for (int i = 0; i < 10; i++)
           likerID[i] = other.likerID[i];

       comments = new Comment * [1];
       comments[0] = new Comment[10];
       for (int i = 0; i < 10; i++)
           comments[0][i] = other.comments[0][i];

       activity = other.activity ? new Activity(*other.activity) : nullptr;
   }
   Post& operator=(const Post& other) {
       if (this == &other)
           return *this;

       delete activity;
       delete[] comments[0];
       delete[] comments;

       ID = other.ID;
       text = other.text;
       noLikes = other.noLikes;
       noComments = other.noComments;
       t = other.t;
       date = other.date;
       yearsAgo = other.yearsAgo;
       originalPost = other.originalPost;

       // Copy likerIDs
       for (int i = 0; i < 10; i++)
           likerID[i] = other.likerID[i];

       comments = new Comment * [1];
       comments[0] = new Comment[10];
       for (int i = 0; i < 10; i++)
           comments[0][i] = other.comments[0][i];

       activity = other.activity ? new Activity(*other.activity) : nullptr;

       return *this;
   }

   Post addPost(int id) {
       string text;
       cout << "Enter post text: ";
       getline(cin, text);
       cout << "Post added successfully!\n";
       time_t now = time(NULL);
       localtime_s(&t, &now);
       date.setHrs(t.tm_hour);
       date.setMin(t.tm_min);
       date.setDay(t.tm_mday);
       date.setMon(t.tm_mon + 1);
       date.setYear(t.tm_year + 1900);
       return Post(id, text, t, date);
   }
   void addLike(int i) // ID of liker
   {
       likerID[this->noLikes] = i;
       this->noLikes++;
   }
   int* getLikers() { return likerID; }
   int getNoLikes() { return this->noLikes; }
   // Wrapers:
   int getHours() { return date.getHrs(); }
   int getMinutes() { return date.getMin(); } // Added return
   int getDays() { return date.getDay(); }
   int getMonths() { return date.getMon(); }
   int getYears() { return date.getYear(); }
   // for mem
   string getText() { return text; }
   void addComment(const Comment& comment) {
       if (noComments < 10) {
           comments[0][noComments++] = comment;
       }
   }

   void addComment(const string& userName, const string& text) {
       if (noComments < 10) {
           comments[0][noComments++] = Comment(userName, text);
       }
   }

   void setActivity(const Activity& act) {
       if (activity == nullptr) {
           activity = new Activity(act);
       }
       else {
           *activity = act;
       }
   }
   bool hasActivity() const { return activity != nullptr; }
   const Activity* getActivity() const { return activity; }

   // destructor
   ~Post() {
       if (activity != nullptr) {
           delete activity;
           activity = nullptr;
       }

       if (comments != nullptr) {
           if (comments[0] != nullptr) {
               delete[] comments[0];
               comments[0] = nullptr;
           }
           delete[] comments;
           comments = nullptr;
       }
   }
   void displayPost(string userName = "") {
       if (isMemory()) {
           // Memory header
           cout << "--- " << userName << " shared a memory --- (" << date.getDay()
               << "/" << date.getMon() << "/" << date.getYear() << ")\n";
           cout << "\"" << text << "\"\n";
           cout << "                               (" << yearsAgo
               << " Years Ago)\n\n";
           originalPost->displayPost(userName);
           return;
       }

       cout << "\033[33m"
           << R"(
       /--------------------------------------------------------------------------\
       |                                                                          
)";
       if (!userName.empty() && hasActivity()) {
           cout << "\t|\t--- " << userName << " " << activity->getType() << " "
               << activity->getValue() << endl;
       }
       cout << "\t|\t\033[1m\"" << text << "\"\033[0m\033[0m\033[33m" << endl;
       cout << "\t|\tPosted at: " << t.tm_hour << ":" << t.tm_min << " on "
           << t.tm_mday << "/" << t.tm_mon + 1 << "/" << t.tm_year + 1900 << endl;
       if (noComments > 0) {
           cout << "\t|\tComments:\n";
           for (int i = 0; i < noComments; i++)
               comments[0][i].displayComments();
       }
       else {
           cout << "\t|\tNo comments yet.";
       }
       cout << R"(
       |                                                                          
       \--------------------------------------------------------------------------/
)"
<< "\033[0m";
   }
   // Memory
   void shareMemory(const string& memoryText, Post* originalPost,
       int yearsDiff) {
       this->text = memoryText;

       time_t now = time(NULL);
       localtime_s(&t, &now);
       date.setHrs(t.tm_hour);
       date.setMin(t.tm_min);
       date.setDay(t.tm_mday);
       date.setMon(t.tm_mon + 1);
       date.setYear(t.tm_year + 1900);

       this->originalPost = originalPost;
       this->yearsAgo = yearsDiff;
   }
   bool isMemory() const { return originalPost != nullptr; }
};

class Page {
   int ID;
   string title;
   int likersIDs[10]; // Likers
   int noLikers;
   Post** posts;
   int noPosts;

public:
   Page() {
       ID = 0;
       title = "";
       noLikers = 0;
       noPosts = 0;
       for (int i = 0; i < 10; i++)
           likersIDs[i] = 0;

       // Add this to fix the crash
       posts = new Post * [1];
       posts[0] = new Post[100];
       for (int i = 0; i < 100; i++)
           posts[0][i] = Post(); // Initialize each post
   }
   Page(int ID, string title) {
       this->ID = ID;
       this->title = title;
       noLikers = 0;
       noPosts = 0;
       for (int i = 0; i < 10; i++)
           likersIDs[i] = 0;

       posts = new Post * [1];
       posts[0] = new Post[100];
       for (int i = 0; i < 100; i++)
           posts[0][i] = Post();
   }

   Post& getPost(int id) { return this->posts[0][id]; }
   int& getNoPosts() { return noPosts; }
   string getTitle() { return title; }
   int getID() { return ID; }
   void addPost() {
       if (noPosts < 100) {
           posts[0][noPosts] = posts[0][noPosts].addPost(noPosts);
           noPosts++;
       }
       else
           cout << "Page is full!\n";
   }
   void displayAllPosts() {
       for (int i = 0; i < noPosts; i++) {
           cout << "Post " << i + 1 << ": " << endl;
           cout << "PAGE: " << title << "Posted: " << endl;
           posts[0][i].displayPost();
       }
   }
   void displayPost(int i) {
       cout << "Post " << i + 1 << ": " << endl;
       cout << "PAGE: " << title << " Posted: " << endl;
       posts[0][i].displayPost();
   }
   void displayAll24Posts(Date CT) {
       for (int i = 0; i < noPosts; i++) {
           int HoursCT = CT.getDay() * 24 + CT.getHrs() + CT.getYear() * 365 * 24 +
               CT.getMon() * 30 * 24;
           int HoursPosts = posts[0][i].getDays() * 24 + posts[0][i].getHours() +
               posts[0][i].getYears() * 365 * 24 +
               posts[0][i].getMonths() * 30 * 24;
           if ((abs(HoursCT - HoursPosts)) <= 24) // 1 Day old only!!
           {
               cout << "Post " << i + 1 << " : " << endl;
               cout << "PAGE: " << title << " Posted: " << endl;
               posts[0][i].displayPost();
           }
           else
               return; // once you get a post older than 24H, leave this func..
       }
   }
   void addComment(const string& Uname, int i, const string& text) {
       posts[0][i].addComment(Uname, text);
   }
   void addLiker(int id) {
       if (noLikers <= 10) {
           likersIDs[noLikers++] = id;
       }
       else {
           cout << "Likers limit exceeded!!" << endl;
       }
   }
   int* getLikersIDs() { return likersIDs; }
   int getNoLikers() { return this->noLikers; }

   ~Page() {
       if (posts != nullptr) {
           for (int i = 0; i < 1; i++) {
               if (posts[i] != nullptr) {
                   delete[] posts[i];
                   posts[i] = nullptr;
               }
           }
           delete[] posts;
           posts = nullptr;
       }
   }
};

class User {
   int ID;
   string name;
   int friendsIDs[10]; // Friend List
   int noFriends;
   int likedIDs[10]; // Pages Liked
   int noLiked;
   Post** posts;
   int noPosts;

public:
   User() {
       ID = 0;
       name = "";
       noFriends = noLiked = noPosts = 0;
       posts = new Post * [1];
       posts[0] = new Post[100];
       for (int i = 0; i < 10; i++) {
           friendsIDs[i] = likedIDs[i] = 0;
       }
   }
   User(int ID, string name) {
       this->ID = ID;
       this->name = name;
       noFriends = 0;
       noLiked = 0;
       noPosts = 0;
       for (int i = 0; i < 10; i++) {
           friendsIDs[i] = likedIDs[i] = 0;
       }
       posts = new Post * [1];
       posts[0] = new Post[100];
       for (int i = 0; i < 100; i++)
           posts[0][i] = Post();
   }

   Post& getPost(int id) // Always return object by ref inside the class!!!!
   {
       return this->posts[0][id];
   }
   int& getNoPosts() { return noPosts; }
   int getID() { return ID; }
   string getName() { return name; }
   void addPost() {
       if (noPosts < 100) {
           posts[0][noPosts] = posts[0][noPosts].addPost(noPosts);
           noPosts++;
       }
       else
           cout << "User is full!\n";
   }
   void displayAllPosts() {
       for (int i = 0; i < noPosts; i++) {
           cout << "Post " << i + 1 << ": " << endl;
           cout << "USER: " << name << " Posted: " << endl;
           posts[0][i].displayPost();
       }
   }
   void displayAll24Posts(Date CT) {
       for (int i = 0; i < noPosts; i++) {
           // Total Hours:
           int HoursCT = CT.getDay() * 24 + CT.getHrs() + CT.getYear() * 365 * 24 +
               CT.getMon() * 30 * 24;
           int HoursPosts = posts[0][i].getDays() * 24 + posts[0][i].getHours() +
               posts[0][i].getYears() * 365 * 24 +
               posts[0][i].getMonths() * 30 * 24;
           if ((abs(HoursCT - HoursPosts)) <= 24) // 1 Day old only!!
           {
               cout << "Post " << i + 1 << " : " << endl;
               cout << "USER: " << name << " Posted: " << endl;
               posts[0][i].displayPost();
           }
           else
               return; // once you get a post older than 24H, leave this func..
       }
   }
   void displayPost(int i) {
       cout << "Post " << i + 1 << ": " << endl;
       cout << "USER: " << name << " Posted: " << endl;
       posts[0][i].displayPost();
   }
   void addComment(User& tar, int i) {
       tar.posts[0][i].addComment(name, ""); // Empty text for now
   }
   void addComment(Page& Ptar, int Pi) { Ptar.addComment(name, Pi, ""); }
   void addFriend(int id) {
       if (id != ID && noFriends <= 10)
           friendsIDs[noFriends++] = id;
       else
           cout << "Wrong Entry" << endl;
   }
   void displayFriends(User* U) {
       cout << "Friends List of " << this->name << " : " << endl;
       for (int i = 0; i < noFriends; i++) {
           cout << (U + friendsIDs[i])->getName() << endl;
       }
   }
   void addLikedPages(int id, Page* P) // adding in user's array + Page's array
   {
       if (noLiked <= 10) {
           likedIDs[noLiked++] = id;
           P[id].addLiker(
               ID); // Page: P[id] main jaa kr uski likersIDs[...] main ID srote kro
           // (for displaying all likers of a page later on)
       }
       else
           cout << "Like Limit Exceeded!!" << endl;
   }
   void displayLikedPages(Page* P) // For USer
   {
       cout << "Pages liked by " << this->name << " are : " << endl;
       for (int i = 0; i < noLiked; i++) {
           cout << (P + likedIDs[i])->getTitle() << endl;
       }
   }
   void displayAllLikersofPage(int idPage, Page* P,
       User* U) // [Kind of a wrapper for Page Class (as
       // User cant be accessed there)]
   {
       // get likerIDs of current obj [Depply?]
       int noLikes = (P + idPage)->getNoLikers();
       int* likers = new int[noLikes];
       for (int i = 0; i < noLikes; i++) {
           likers[i] =
               (P + idPage)->getLikersIDs()[i]; // extracting IDs of users who have
           // liked Page: idPage
       }

       // match with all users [IDs] and cout req
       cout << "The Page: " << (P + idPage)->getTitle()
           << " has following likers: " << endl;
       for (int i = 0, k = 0; i < 10 && k < noLikes;
           i++) // 10 is the number of users in program... (Filhall Dummy)
       {
           if (likers[k] == (U + i)->getID()) {
               cout << (U + i)->getName() << endl;
               k++;
           }
       }
       delete[] likers;
   }
   void likePost(User& tar, int id) // of tar's post id
   {
       if (tar.getID() != this->ID)
           tar.getPost(id).addLike(
               this->ID); // tar (1) ki post 0 (id) pr 0 (this->ID) ka like
       else
           cout << "Can't like your own Post!!" << endl;

   } // Working fine so far
   void displayAllLikesofPost(int id,
       User* U) // Display all Likes of the Post "id"
   {
       // Copying Deeply the likes array in post class [Loading in base]
       int noLikes = posts[0][id].getNoLikes();
       int* likers = new int[noLikes];
       for (int i = 0; i < noLikes; i++) {
           likers[i] = posts[0][id].getLikers()[i];
       }
       /*for (int i = 0; i < noLikes; i++)
       {
           cout << likers[i];
       }*/
       cout << "The Post by " << name << " has following likes: " << endl;
       for (int i = 0, k = 0; i < 10 && k < noLikes;
           i++) // 10 is the number of users in program... (Filhall Dummy)
       {
           if (likers[k] == (U + i)->getID()) {
               cout << (U + i)->getName() << endl;
               k++;
           }
       }
       delete[] likers;
   }
   void viewFriendsPosts(User* Users, Date CT) {
       for (int i = 0; i < noFriends; i++) {
           Users[friendsIDs[i]].displayAll24Posts(
               CT); // going in the body of all friends!!
       }
   }
   void viewLikedPagesPosts(Page* Pages, Date CT) {
       for (int i = 0; i < noFriends; i++) {
           Pages[likedIDs[i]].displayAll24Posts(
               CT); // going in the body of all liked Pages!!
       }
   }
   void viewHome(User* Users, Page* Pages,
       Date CT) // Kind of a Wrapper (JUST)...
   {
       viewFriendsPosts(Users, CT);
       viewLikedPagesPosts(Pages, CT);
   }
   // Memory
   void shareMemory(int postId, const string& memoryText, Post* originalPost,
       int yearsDiff) {
       if (postId >= 0 && postId < noPosts) {
           posts[0][postId].shareMemory(memoryText, originalPost, yearsDiff);
       }
   }
   ~User() {
       if (posts != nullptr) {
           for (int i = 0; i < 1; i++) {
               if (posts[i] != nullptr) {
                   delete[] posts[i];
                   posts[i] = nullptr;
               }
           }
           delete[] posts;
           posts = nullptr;
       }
   }
};

//-------RUN--------------------------------------------------

class SocialNetworkApp {
public:
   SocialNetworkApp() {}
   void Run() {
       cout << "\033[34m"
           << R"(
                          /========================================\
                          |                                        |
                          |        WELCOME TO THE ReLive           |
                          |                APP                     |
                          |                                        |
                          \========================================/
       )"
           << "\033[0m" << endl;
       Date systemDate(12, 0, 15, 11, 2017);
       cout << "\033[91m=========================================================="
           "==========================================\033[0m"
           << endl;
       cout << "\t\t\t\033[36mCommand: Set current System Date 15 11 2017\033[0m"
           << endl;
       cout << endl;
       cout << "\t\t\t\t\033[92m System Date: 15/11/2017" << endl;
       cout << "\033[91m=========================================================="
           "==========================================\033[0m"
           << endl;

       cout << "\033[34m"
           << R"(
                          /========================================\
                          |                                        |
                          |      Redirecting to LogIn Page...      |
                          |                                        |
                          \========================================/
       )"
           << "\033[0m";

       // Users creating:
       User** users = new User * [1];
       users[0] = new User[15]();

       new (&users[0][2]) User(2, "Amna Akram");
       new (&users[0][3]) User(3, "Waheed Khan");
       new (&users[0][4]) User(4, "Burhan Tahir");
       new (&users[0][7]) User(7, "Imran Khan");
       new (&users[0][11]) User(11, "Ahsan Ali");
       new (&users[0][12]) User(12, "Ali Ahmed");

       // Create pages
       Page** pages = new Page * [1];
       pages[0] = new Page[10]();

       // Initializ=ing specific pages
       new (&pages[0][1]) Page(1, "Food Fusion");
       new (&pages[0][2]) Page(2, "Al Jazeera English");
       new (&pages[0][5]) Page(5, "Rumi Quotes");
       new (&pages[0][9]) Page(9, "BBC News");
       // friendships
       users[0][7].addFriend(3);  // Abdullah adds Waheed as friend
       users[0][7].addFriend(11); // Abdullah adds Ahsan as friend
       users[0][7].addFriend(12); // Abdullah adds Ali as friend

       // liked pages
       users[0][7].addLikedPages(1, *pages); // Food Fusion
       users[0][7].addLikedPages(2, *pages); // Al Jazeera English
       users[0][7].addLikedPages(5, *pages); // Rumi Quotes
       users[0][7].addLikedPages(9, *pages); // BBC News

       // Creating posts with different dates
       tm post1Time = { 0 };
       post1Time.tm_year = 2017 - 1900;
       post1Time.tm_mon = 11 - 1;
       post1Time.tm_mday = 14;
       Post post1(1, "OOP Project Started Yayy...", post1Time,
           Date(12, 0, 14, 11, 2017));
       post1.setActivity(Activity("is feeling", "excited"));
       users[0][3].getPost(0) = post1;
       users[0][3].getNoPosts()++;

       tm post2Time = post1Time;
       Post post2(2, "Waiting for Weekend", post2Time, Date(12, 0, 14, 11, 2017));
       users[0][3].getPost(1) = post2;
       users[0][3].getNoPosts()++;

       tm post3Time = post1Time;
       Post post3(3, "Waiting for Result", post3Time, Date(12, 0, 14, 11, 2017));
       users[0][12].getPost(0) = post3;
       users[0][12].getNoPosts()++;

       tm post4Time = post1Time;
       Post post4(4, "Try this at home...", post4Time, Date(12, 0, 14, 11, 2017));
       post4.setActivity(Activity("is making", "Kashmiri Chai (Pink Tea)"));
       pages[0][1].getPost(0) = post4;
       pages[0][1].getNoPosts()++;

       tm post5Time = post1Time;
       Post post5(5,
           "Oil drilling in Alaska's indigenous communities is on the "
           "table again.",
           post5Time, Date(12, 0, 14, 11, 2017));
       pages[0][2].getPost(0) = post5;
       pages[0][2].getNoPosts()++;

       tm post6Time = post1Time;
       Post post6(6, "Be free of possessing things - Rumi", post6Time,
           Date(12, 0, 14, 11, 2017));
       pages[0][5].getPost(0) = post6;
       pages[0][5].getNoPosts()++;

       tm post7Time = post1Time;
       Post post7(7, "Happy Birthday to my dear Mom", post7Time,
           Date(12, 0, 14, 11, 2017));
       post7.setActivity(Activity("is celebrating", "a birthday"));
       users[0][7].getPost(0) = post7;
       users[0][7].getNoPosts()++;

       tm post8Time = { 0 };
       post8Time.tm_year = 2017 - 1900;
       post8Time.tm_mon = 10 - 1;
       post8Time.tm_mday = 14;
       Post post8(8, "Happy Birthday to my dear Father", post8Time,
           Date(12, 0, 14, 10, 2017));
       post8.setActivity(Activity("is celebrating", "a birthday"));
       users[0][7].getPost(1) = post8;
       users[0][7].getNoPosts()++;

       tm post9Time = { 0 };
       post9Time.tm_year = 2015 - 1900;
       post9Time.tm_mon = 11 - 1;
       post9Time.tm_mday = 15;
       Post post9(9,
           "Got D in toughest subject... Thanks God I am Pass finally...",
           post9Time, Date(12, 0, 15, 11, 2015));
       post9.setActivity(Activity("is celebrating", "Success"));
       users[0][7].getPost(2) = post9;
       users[0][7].getNoPosts()++;

       tm post10Time = { 0 };
       post10Time.tm_year = 2017 - 1900;
       post10Time.tm_mon = 11 - 1;
       post10Time.tm_mday = 10;
       Post post10(10, "Sunday Special Breakfast for our followers...", post10Time,
           Date(12, 0, 10, 11, 2017));
       post10.setActivity(Activity("is making", "Halwa Puri"));
       pages[0][1].getPost(1) = post10;
       pages[0][1].getNoPosts()++;

       // Add comments to posts using the string overload version
       post1.addComment("Amna Akram", "Best of Luck");
       post1.addComment("Imran Khan", "Interesting");

       post2.addComment("Saad Ali", "Any plans for Get Together?");
       post2.addComment("Imran Khan", "Yes BBQ");
       post2.addComment("Nimra Batool", "Lunch Buffet please");

       Comment comment3("Saad Ali", "Any plans for Get Together?");
       Comment comment4("Imran Khan", "Yes BBQ");
       Comment comment5("Nimra Batool", "Lunch Buffet please");
       post2.addComment(comment3);
       post2.addComment(comment4);
       post2.addComment(comment5);
       // When executing commands that add comments:
       // cout << "\033[36mCommand: PostComment(post4, Good Luck for your Result)"
       // << endl; post4.addComment("Imran Khan", "Good Luck for your Result");
       // cout << endl;
       cout << endl;
       post5.addLike(2); // Amna Akram
       post5.addLike(3); // Waheed Khan
       post5.addLike(4); // Burhan Tahir

       // Set current user to u7 (Imran Khan)
       User* currentUser = &users[0][7];

       cout << "\033[91m=========================================================="
           "==========================================\033[0m"
           << endl;
       cout << "\t\t\t\t\033[36mCommand: Set current user \"u7\"" << endl;
       cout << endl;
       cout << "\033[92m\t\t\t" << currentUser->getName()
           << " successfully set as Current User" << endl;
       cout << "\033[91m=========================================================="
           "==========================================\033[0m"
           << endl;
       cout << endl;
       // Execute all commands as per sample run
       cout << "\t\t\t\t\033[36m  Command: View Friend List" << endl;
       cout << "\033[92m__________________________________________________________"
           "__________________________________________\033[0m"
           << endl;
       currentUser->displayFriends(*users);
       cout << endl;
       cout << "\033[91m=========================================================="
           "==========================================\033[0m"
           << endl;
       cout << endl;
       cout << "\t\t\t\t\033[36m  Command: View Liked Pages" << endl;
       cout << "\033[92m__________________________________________________________"
           "__________________________________________\033[0m"
           << endl;

       currentUser->displayLikedPages(*pages);
       cout << endl;
       cout << "\033[91m=========================================================="
           "==========================================\033[0m"
           << endl;
       cout << endl;

       cout << "\t\t\t\t   \033[36m  Command: View Home" << endl;
       cout << "\033[92m__________________________________________________________"
           "__________________________________________\033[0m"
           << endl;

       currentUser->viewHome(*users, *pages, systemDate);
       cout << "\033[91m=========================================================="
           "==========================================\033[0m"
           << endl;
       cout << endl;

       cout << "\t\t\t\t\033[36mCommand: View TimeLine" << endl;
       cout << "\033[92m__________________________________________________________"
           "__________________________________________\033[0m"
           << endl;

       currentUser->displayAllPosts(); // NOT WOKING
       cout << endl;
       cout << "\033[91m=========================================================="
           "==========================================\033[0m"
           << endl;
       cout << endl;

       cout << "\t\t\t      \033[36mCommand: ViewLikedList(post5)" << endl;
       cout << "\033[92m__________________________________________________________"
           "__________________________________________\033[0m"
           << endl;

       // helper function to display who liked post5
       //  stroed in pages[2].getPost(0) = post5;
       int* postlikers = post5.getLikers();
       int nolikes = post5.getNoLikes();
       cout << "Post Liked By:" << endl;
       for (int i = 0; i < nolikes; i++) {
           cout << users[0][postlikers[i]].getName() << endl;
       }
       cout << "\033[91m=========================================================="
           "==========================================\033[0m"
           << endl;
       cout << endl;

       cout << "\t\t\t\t\033[36mCommand: LikePost(post5)" << endl;
       cout << "\033[92m__________________________________________________________"
           "__________________________________________\033[0m"
           << endl;

       post5.addLike(7); // Imran Khan likes post5
       cout << "\t\t\t      \033[36mCommand: ViewLikedList(post5)" << endl;
       cout << "\033[92m__________________________________________________________"
           "__________________________________________\033[0m"
           << endl;

       postlikers = post5.getLikers();
       nolikes = post5.getNoLikes();
       for (int i = 0; i < nolikes; i++) {
           cout << users[0][postlikers[i]].getName() << endl;
       }
       cout << "\033[91m=========================================================="
           "==========================================\033[0m"
           << endl;
       cout << endl;

       cout << "\t\t  \033[36mCommand: PostComment(post4, Good Luck for your "
           "Result)"
           << endl;
       cout << "\033[92m__________________________________________________________"
           "__________________________________________\033[0m"
           << endl;

       Comment newComment("Imran Khan", "Good Luck for your Result");
       post4.addComment(newComment.getUserName(), newComment.getText());
       Comment newComment1("Imran Khan", "abc");
       post4.addComment(newComment1.getUserName(), newComment1.getText());
       // post4.addComment(newComment);
       cout << endl;

       cout << "\t\t\t\t\033[36mCommand: ViewPost(post4)" << endl;
       cout << "\033[92m__________________________________________________________"
           "__________________________________________\033[0m"
           << endl;

       post4.displayPost(pages[0][1].getTitle());
       // cout << "Imran Khan wrote: \"Good Luck for your Result\"" << endl;
       cout << endl;
       cout << "\033[91m=========================================================="
           "==========================================\033[0m"
           << endl;
       cout << endl;

       cout << "\t\t    \033[36mCommand: PostComment(post8, Thanks for the wishes)"
           << endl;
       cout << "\033[92m__________________________________________________________"
           "__________________________________________\033[0m"
           << endl;

       Comment newComment2("Imran Khan", "Thanks for the wishes");
       // post8.addComment(newComment2);
       post8.addComment(newComment2.getUserName(), newComment2.getText());
       cout << endl;

       cout << "\t\t\t\t\033[36mCommand: ViewPost(post8)" << endl;
       cout << "\033[92m__________________________________________________________"
           "__________________________________________\033[0m"
           << endl;

       post8.displayPost(currentUser->getName());
       // cout << "Imran Khan wrote: \"Thanks for the wishes\"" << endl;
       cout << endl;
       cout << "\033[91m=========================================================="
           "==========================================\033[0m"
           << endl;
       cout << endl;

       // Memory:
       cout << "\t\t\t\t\033[36mCommand: SeeYourMemories()" << endl;
       cout << "\033[92m__________________________________________________________"
           "__________________________________________\033[0m"
           << endl;

       cout << "\t\t\b\b\033[31mWe hope you enjoy looking back and sharing your "
           "memories on ReLive"
           << endl;
       cout << "\t\t\tApp, from the most recent to those long ago!!\033[0m"
           << endl;
       Post* memoryP = &post9;

       cout << endl
           << "On this Day " << systemDate.getYear() - memoryP->getYears()
           << " year ago " << endl;
       memoryP->displayPost(currentUser->getName());
       cout << endl;
       cout << "\033[91m=========================================================="
           "==========================================\033[0m"
           << endl;
       cout << endl;

       cout << "\t\033[36mCommand: ShareMemory(post10, \"Never thought I will be "
           "specialist "
           "in this field...\")"
           << endl;
       cout << "\033[92m__________________________________________________________"
           "__________________________________________\033[0m"
           << endl;

       Post memoryPost(11, "", post1Time, Date(12, 0, 15, 11, 2017));
       memoryPost.shareMemory(
           "Never thought I will be specialist in this field...", &post9, 2);
       users[0][7].getPost(3) = memoryPost;
       cout << endl;
       cout << "\033[91m=========================================================="
           "==========================================\033[0m"
           << endl;
       cout << endl;

       cout << "\t\t\t\t\033[36mCommand: View TimeLine" << endl;
       cout << endl;
       cout << "\t\t\t       " << currentUser->getName() << " --- Time Line" << endl;
       cout << "\033[92m__________________________________________________________"
           "__________________________________________\033[0m"
           << endl;
       cout << endl;
       currentUser->displayAllPosts();
       cout << "\033[91m=========================================================="
           "==========================================\033[0m"
           << endl;
       cout << endl;

       cout << "\t\t\t\t\033[36mCommand: ViewPage(p1)" << endl;
       cout << "\033[92m__________________________________________________________"
           "__________________________________________\033[0m"
           << endl;

       pages[0][1].displayAllPosts();
       cout << endl;
       cout << "\033[91m=========================================================="
           "==========================================\033[0m"
           << endl;
       cout << endl;

       cout << "\t\t\t     \033[36mCommand: Set current user \"u11\"" << endl;
       cout << "\033[92m__________________________________________________________"
           "__________________________________________\033[0m"
           << endl;
       currentUser = &users[0][11];
       cout << "\t\t\t" << currentUser->getName()
           << " successfully set as Current User" << endl
           << endl;
       cout << "\033[91m=========================================================="
           "==========================================\033[0m"
           << endl;
       cout << endl;

       cout << "\t\t\t\t \033[36mCommand: ViewHome" << endl;
       cout << "\033[92m__________________________________________________________"
           "__________________________________________\033[0m"
           << endl;
       currentUser->viewHome(*users, *pages, systemDate);
       cout << "\033[91m=========================================================="
           "==========================================\033[0m"
           << endl;
       cout << endl;
       cout << "\t\t\t       \033[36mCommand: ViewTimeline" << endl;
       cout << "\033[92m__________________________________________________________"
           "__________________________________________\033[0m"
           << endl;
       currentUser->displayAllPosts();
       cout << "\033[91m=========================================================="
           "==========================================\033[0m"
           << endl;
       cout << endl;

       // Delete:
       if (users != nullptr) {
           delete[] users[0];
           delete[] users;
           users = nullptr;
       }

       if (pages != nullptr) {
           delete[] pages[0];
           delete[] pages;
           pages = nullptr;
       }
   }
};

int main() {
   SocialNetworkApp app;
   app.Run();
   return 0;
}

// Color Schoeme:
//\033[30m - Black
//\033[91m - Red
//\033[92m - Green
//\033[33m - Yellow
//\033[34m - Blue
//\033[35m - Magenta
//\033[36m - Cyan
//\033[37m - White
// BRIGHT_BLACK   "\033[90m"
// BRIGHT_RED     "\033[91m"
// BRIGHT_GREEN   "\033[92m"
// BRIGHT_YELLOW  "\033[93m"
// BRIGHT_BLUE    "\033[94m"
// BRIGHT_MAGENTA "\033[95m"
// BRIGHT_CYAN    "\033[96m"
// BRIGHT_WHITE���"\033[97m"
////\033[0m - Reset to default color
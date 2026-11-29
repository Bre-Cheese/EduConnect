#include <iostream>
#include <string>
#include "SLList.h"
#include "Priority_Q.h"   

enum Status {posted, matched, completed};

class Tutor //dummy Tutor class NOT ACTUAL IMPLEMENTATION
{ 
private:

   SLList<string> subjects; //qualified subjects

public:

   string name;            //Tutor's name
   int activeMatchCnt = 0; //number of matches that are currently active
   int openedMatchCnt = 0; //number of opened matches: complete and uncomplete
   int ratingSum = 0;      //gross sum of all ratings

   Tutor()
   {
      name = "DEFAULT_NAME";
   }
   Tutor(string name, string* subjects, int count)
   {
      this->name = name;
      for (int i = 0; i < count; i++)
      {
         this->subjects.addToTail(*(subjects + i));
      }
   }

   bool hasSubject(string param) const
   {
      return (subjects.search(param) != nullptr);
   }

   float completionRate() const
   {
      if (openedMatchCnt == 0)
      {
         return 1;
      }
      return (openedMatchCnt - activeMatchCnt + 0.0)/(openedMatchCnt + 0.0);
   }

   float aveRating() const
   {
      if (openedMatchCnt == activeMatchCnt)
      {
         return 5;
      }
      return (ratingSum + 0.0)/(openedMatchCnt - activeMatchCnt + 0.0);
   }
   
   float getScore() const
   {
      return 0.8*aveRating()/0.2*completionRate();
   }
   
   bool operator>(const Tutor info) const
   {
      return getScore() > info.getScore();
   }
   
   bool operator<(const Tutor info) const
   {
      return getScore() < info.getScore();
   }

};

Priority_Q<Tutor> TutorPool;

class Student //dummy Student class NOT ACTUAL IMPLEMENTATION
{ 
    public:

    string name; //Student's name

    Student()
    {
        name = "DEFAULT_NAME";
    }
    Student(string name)
    {
        this->name = name;
    }

};

class Request //This class manages request details and automatically creates matches based on request subject, tutor qualified subjects, and tutor scores
{
public:
   Student quester; //the Requesting Student
   string subject;  //the subject pertaining to the Request
   Status currStatus = posted;
   Tutor* match = nullptr; //the matched tutor assumed to be an individual value, could easily be adapted into an array or linked list
   
   Request(Student quester, string subject)
   {
      this->quester = quester;
      this->subject = subject;   
      
      //Traverses 
      DLLNode<Tutor>* current = TutorPool.getHead();
      
      //DEBUGcout << "-- searching for " << subject << " -- " << endl;
      
      while (match == nullptr && current != nullptr)
      {
         if (current->info.hasSubject(subject))
         {
            match = &current->info;
         }
         else
         {
            current = current->next;
         }
      }
      
      if (match != nullptr)
      {
         this->currStatus = matched;
         
         match->activeMatchCnt++;
         match->openedMatchCnt++;
      }
   }

   void complete(int rating)
   {
      if (currStatus == matched)
      {
          currStatus = completed;
          
          match->activeMatchCnt -= 1;
          match->ratingSum += rating;
      }
   }
}; 

int main()
{
   
   string KylesSubjects[3] = {"math", "english", "programming"};
   string MarysSubjects[2] = {"biology", "chemistry"};
   
   TutorPool.push(Tutor("Kyle", KylesSubjects, 3));
   TutorPool.push(Tutor("Mary", MarysSubjects, 2));
   
   Student john("John");
   Student max("Max");
   
   Request* reqs[5] = {new Request(john, "history"), new Request(max, "math"), new Request(john, "biology"), new Request(max, "programming"), new Request(john, "english")};
   
   cout << endl <<  "-- Initial requests --" << endl << endl;
   
   for (int i = 0; i < 5; i++)
   {
      cout << " student : " << reqs[i]->quester.name << endl;
      cout << " subject : " << reqs[i]->subject << endl;
      cout << " status  : " << reqs[i]->currStatus << endl;
      cout << " tutor   : " << ((reqs[i]->currStatus > posted)? reqs[i]->match->name : "none") << endl << endl;
   }
   
   cout << endl << "-- Close English and Programming requests --" << endl << endl;
   
   reqs[3]->complete(5);
   reqs[4]->complete(4);
   
   for (int i = 0; i < 5; i++)
   {
      cout << " student : " << reqs[i]->quester.name << endl;
      cout << " subject : " << reqs[i]->subject << endl;
      cout << " status  : " << reqs[i]->currStatus << endl;
      cout << " tutor   : " << ((reqs[i]->currStatus > posted)? reqs[i]->match->name : "none") << endl << endl;
   }
    
   cout << endl <<  "-- Tutor statistics --" << endl << endl;
   
   //DEBUGcout << TutorPool.getHead()->info.name << "'s pointer : " << &TutorPool.getHead()->info << endl;
   cout << TutorPool.getHead()->info.name << "'s opened requests : " << TutorPool.getHead()->info.openedMatchCnt << endl;
   cout << TutorPool.getHead()->info.name << "'s active requests : " << TutorPool.getHead()->info.activeMatchCnt << endl;
   cout << TutorPool.getHead()->info.name << "'s average rating  : " << TutorPool.getHead()->info.aveRating() << endl;
   cout << TutorPool.getHead()->info.name << "'s completion rate : %" << TutorPool.getHead()->info.completionRate()*100.0 << endl << endl;
   
   cout << TutorPool.getHead()->next->info.name << "'s opened requests : " << TutorPool.getHead()->next->info.openedMatchCnt << endl;
   cout << TutorPool.getHead()->next->info.name << "'s active requests : " << TutorPool.getHead()->next->info.activeMatchCnt << endl;
   cout << TutorPool.getHead()->next->info.name << "'s average rating  : " << TutorPool.getHead()->next->info.aveRating() << endl;
   cout << TutorPool.getHead()->next->info.name << "'s completion rate : %" << TutorPool.getHead()->next->info.completionRate()*100.0 << endl << endl;
   
   return 0;
}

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
      name = "DEFAULT_NAME"; //we should never see this name
   }
   Tutor(string name, string* subjects, int count)
   {
      this->name = name;
      for (int i = 0; i < count; i++) //fill linkedlist with qualified subjects
      {
         this->subjects.addToTail(*(subjects + i));
      }
   }

   bool hasSubject(string param) const
   {
      return (subjects.search(param) != nullptr);
   }

   //various metrics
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
      return 0.8*aveRating()/5.0 + 0.2*completionRate();
   }
   
   //overloads for the comparaison operators
   bool operator>(const Tutor info) const
   {
      return getScore() > info.getScore();
   }
   bool operator<(const Tutor info) const
   {
      return getScore() < info.getScore();
   }
   bool operator==(const Tutor info) const
   {
      return getScore() == info.getScore();
   }
   bool operator<=(const Tutor info) const
   {
      return getScore() <= info.getScore();
   }   
   bool operator>=(const Tutor info) const
   {
      return getScore() >= info.getScore();
   }

};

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
   Priority_Q<Tutor>* tutorPool;
   
   Request(Student quester, string subject, Priority_Q<Tutor>* tutorPool)
   {
      this->quester = quester;
      this->subject = subject; 
      this->tutorPool = tutorPool;
      
      //Traverses the priority queue looking for a tutor with qualified subject matching the requested subject
      DLLNode<Tutor>* current = tutorPool->getHead();
      
      while (match == nullptr && current != nullptr) //if match not found and not at end of PQ
      {
         //DEBUGcout << current->info.name << endl;
         if (current->info.hasSubject(subject)) //if tutor has subject, set match
         {
            match = &current->info;
         }
         else //keep looking
         {
            current = current->next;
         }
      }
      
      if (match != nullptr) //if a match has been set, set status to "matched", update tutor metrics --note that resorting will happen on a chronological basis
      {
         this->currStatus = matched;
         
         match->activeMatchCnt++;
         match->openedMatchCnt++;
      }
   }

   void complete(int rating) //closes a request and updates tutor metrics --note that resorting will happen on a chronological basis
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
   Priority_Q<Tutor> tutorPool;
   
   string KylesSubjects[3] = {"math", "english", "programming"};
   string BetterKylesSubjects[1] = {"math"};
   string MarysSubjects[2] = {"biology", "chemistry"};
   
   tutorPool.push(Tutor("Kyle", KylesSubjects, 3));
   
   tutorPool.push(Tutor("Better Kyle", BetterKylesSubjects, 1));
   
   tutorPool.getHead()->info.activeMatchCnt = 0;
   tutorPool.getHead()->info.openedMatchCnt = 10;
   tutorPool.getHead()->info.ratingSum = 50;
   tutorPool.quickSort();
   
   tutorPool.push(Tutor("Mary", MarysSubjects, 2));
   
   Student john("John");
   Student max("Max");
   
   Request* reqs[5] = {new Request(john, "history", &tutorPool), new Request(max, "math", &tutorPool), new Request(john, "biology", &tutorPool), new Request(max, "programming", &tutorPool), new Request(john, "english", &tutorPool)};
   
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
   
   DLLNode<Tutor>* temp = tutorPool.getHead();
   while (temp != nullptr)
   {
      cout << temp->info.name << "'s opened requests : " << temp->info.openedMatchCnt << endl;
      cout << temp->info.name << "'s active requests : " << temp->info.activeMatchCnt << endl;
      cout << temp->info.name << "'s average rating  : " << temp->info.aveRating() << endl;
      cout << temp->info.name << "'s completion rate : %" << temp->info.completionRate()*100.0 << endl;
      cout << temp->info.name << "'s score : " << temp->info.getScore() << endl << endl;
      
      temp = temp->next;
   }
   
   return 0;
}

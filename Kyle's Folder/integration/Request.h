#ifndef REQUEST_H
#define REQUEST_H

#include "Priority_Q.h"
#include "User_Management.h"

using namespace std;

class Request //This class manages request details and automatically creates matches based on request subject, tutor qualified subjects, and tutor scores
{

private:

   enum Status {posted, matched, completed};
   enum UrgencyLevel {low, medium, high};
   
public:
   Student quester; //the Requesting Student
   string subject;  //the subject pertaining to the Request
   Status currStatus = posted;
   UrgencyLevel urgency;
   Tutor* match = nullptr; //the matched tutor assumed to be an individual value, could easily be adapted into an array or linked list
   Priority_Q<Tutor>* tutorPool;
   
   Request(Student quester, string subject, int urgency)
   {
      this->quester = quester;
      this->subject = subject;
      this->urgency = (UrgencyLevel)urgency;
      this->tutorPool = tutorPool;
   }
   Request(){}
   
   bool makeMatch(Priority_Q<Tutor>* tutorPoolIn)
   {
      //Traverses the priority queue looking for a tutor with qualified subject matching the requested subject
      Priority_Q<Tutor>* tutorPool = tutorPoolIn;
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
      
      return match != nullptr;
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
   
   bool operator>(const Request comp)
   {
      return urgency > comp.urgency;
   }
   bool operator<(const Request comp)
   {
      return urgency < comp.urgency;
   }
   bool operator>=(const Request comp)
   {
      return urgency >= comp.urgency;
   }
   bool operator<=(const Request comp)
   {
      return urgency <= comp.urgency;
   }
   bool operator==(const Request comp)
   {
      return urgency == comp.urgency;
   }
   
   //for searching on subject name
   bool operator==(const string comp)
   {
      return subject == comp;
   }
}; 

#endif

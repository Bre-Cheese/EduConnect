#pragma once

#include "Priority_Q.h"
#include "User_Management.h"
#include "SLList.h"

using namespace std;

class Request //This class manages request details and automatically creates matches based on request subject, tutor qualified subjects, and tutor scores
{ 
public:

   enum Status {posted, pending, matched, completed};
   enum UrgencyLevel {low, medium, high};

   Student* quester; //the Requesting Student
   Tutor* match = nullptr; //the matched tutor assumed to be an individual value, could easily be adapted into an array or linked list
   
   string subject;  //the subject pertaining to the Request
   string desc;
   
   Status currStatus = posted;
   UrgencyLevel urgency;
   
   SLList<Tutor*> deniedTutors;
   
   
   Request(Student* quester, string subject, string desc, UrgencyLevel urgency)
   {
      this->quester = quester;
      this->subject = subject;
      this->desc = desc;
      this->urgency = urgency;
   }
   Request(){}

   // Getters
    Student* getQuester() const {
        return quester;
    }

    string getSubject() const {
        return subject;
    }

    string getDesc() const {
        return desc;
    }

    UrgencyLevel getUrgency() const {
        return urgency;
    }

    // Setters
    void setQuester(Student* quester) {
        this->quester = quester;
    }

    void setSubject(string subject) {
        this->subject = subject;
    }

    void setDesc(string desc) {
        this->desc = desc;
    }

    void setUrgency(UrgencyLevel urgency) {
        this->urgency = urgency;
    }
   
   bool makeMatch(Priority_Q<Tutor*>* tutorPoolIn)
   {
      //Traverses the priority queue looking for a tutor with qualified subject matching the requested subject
      DLLNode<Tutor*>* current = tutorPoolIn->getHead();
      
      while (match == nullptr && current != nullptr) //if match not found and not at end of PQ
      {
         //DEBUGcout << current->info.name << endl;
         if (deniedTutors.search(*(current->info)) == nullptr) //if request is not already denied
         {
            if (current->info->hasSubject(subject)) //if tutor has subject, set match
            {
               match = current->info;
            }
            else //keep looking
            {
               current = current->next;
            }
         }
         else //keep looking
         {
            current = current->next;
         }
      }
      
      if (match != nullptr) //if a match has been set, set status to "pending"
      {
         this->currStatus = pending;
      }
      
      return match != nullptr;
   }
   
   void acceptProposal()
   {
        currStatus = matched;
         
         match->activeMatchCnt++;
         match->openedMatchCnt++;
   }
     
   void denyProposal()
   {
       deniedTutors.addToHead(match);
       match = nullptr;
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

#include <iostream>
#include <string>
#include "SLList.h"
#include "Max_Heap.h"   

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

   bool hasSubject(string param)
   {
      ////.311 << endl;
      //cout << "param " << subjects.search(param) << endl;
      return (subjects.search(param) == nullptr);
   }

    float completionRate()
    {
        return (openedMatchCnt - activeMatchCnt + 0.0)/(openedMatchCnt + 0.0);
    }

    float aveRating()
    {
        return (ratingSum + 0.0)/(openedMatchCnt - activeMatchCnt + 0.0);
    }

};

Max_Heap<Tutor*> TutorPool;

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

class Request //mostly a dummy Request class with real matching algorithm initial prototype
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
       
      //.1 << endl;      
      
      //the following is just a simple traversal of the Tutor pool
      //in following iterations, the Tutor pool may be stored as a priority queue or under another structure, this may affect traversal
      SLList<Tutor*> searched;
      
      //cout << "b size " << TutorPool.getSize() << endl;
      
      searched.addToTail(TutorPool.pop());
      
      //.2 << endl;
      
      //cout << "a size " << TutorPool.getSize() << endl;
      
      while (TutorPool.getSize() >= 0 && match == nullptr)
      {
         // " << TutorPool.getSize() << endl;
       
         //.3 << endl;
         //cout << "subject found? " << (searched.getTail()->getInfo()->hasSubject(subject)) << endl;
         //.31 << endl;
         
         //DEBUGcout << index->getInfo()->name << " " << ((match == nullptr)? "..." : " ");
         
         //cout << "searching " << searched.getTail()->getInfo()->name << endl;
         
         if (searched.getTail()->getInfo()->hasSubject(subject))
         {
            
            //.4 << endl;
            
            //DEBUGcout << "match" << endl;
            currStatus = matched;
            
            match = searched.getTail()->getInfo();
            
            match->openedMatchCnt += 1;
            match->activeMatchCnt += 1;
         }
         else
         {
            //.41 << endl;
            //cout << TutorPool.pop() << endl;
            //.42 << endl;
            
            searched.addToTail(TutorPool.pop());
            
         }
      }
      
      while (searched.getHead() != nullptr)
      {
         TutorPool.insert(searched.deleteFromHead());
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
   
   string KylesSubjects[3] = {"Math", "English", "Programming"};
   string MarysSubjects[2] = {"Biology", "Chemistry"};
    
   // << endl;
   
   TutorPool.insert(new Tutor("Kyle", KylesSubjects, 3));
   TutorPool.insert(new Tutor("Mary", MarysSubjects, 2));
   
   //cout << "i size " << TutorPool.getSize() << endl;
   
   // << endl;
   
   Student john("John");
   Student max("Max");
   
   // << endl;
   
   Request* reqs[5] = {new Request(john, "History"), new Request(max, "Math"), new Request(john, "Biology"), new Request(max, "Programming"), new Request(john, "English")};
   
   // << endl;
   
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
   
   cout << " Kyle's average rating  : " << TutorPool.getRoot()->key->aveRating() << endl;
   cout << " Kyle's completion rate : %" << TutorPool.getRoot()->key->completionRate()*100.0 << endl << endl;
   
   return 0;
}

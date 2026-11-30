#include <iostream>
#include <string>
#include "SLList.h"
#include "Priority_Q.h"   
#include "User_Management.h"
#include "Request.h"

int main()
{
   enum Status {posted, matched, completed};
   enum UrgencyLevel {low, medium, high};
   
   Priority_Q<Tutor> tutorPool;
   Priority_Q<Request> unprocessedReqs;
   SLList<Request> processedReqs;
   
   string KylesSubjects[3] = {"math", "english", "programming"};
   string BetterKylesSubjects[1] = {"math"};
   string MarysSubjects[2] = {"biology", "chemistry"};
   
   tutorPool.push(Tutor("Kyle", "test@fake.jk", KylesSubjects, 3));
   
   tutorPool.push(Tutor("Better Kyle", "test@faker.jk", BetterKylesSubjects, 1));
   
   tutorPool.getHead()->info.activeMatchCnt = 0;
   tutorPool.getHead()->info.openedMatchCnt = 10;
   tutorPool.getHead()->info.ratingSum = 50;
   tutorPool.quickSort();
   
   tutorPool.push(Tutor("Mary", "fake@test.jk", MarysSubjects, 2));
   
   Student john("John", "stdnt@fake.jk");
   Student max("Max", "stdnt2@fake.jk");
   
   unprocessedReqs.push( Request(john, "history",     low   ) ); 
   unprocessedReqs.push( Request(max,  "math",        medium) );
   unprocessedReqs.push( Request(john, "biology",     low   ) );
   unprocessedReqs.push( Request(max,  "programming", medium) );
   unprocessedReqs.push( Request(john, "english",     high  ) );
   
   cout << endl <<  "-- Initial requests --" << endl << endl;
   
   DLLNode<Request>* tempUnReq = unprocessedReqs.getHead();
   while (tempUnReq != nullptr)
   {
      cout << " student : " << tempUnReq->info.quester.name << endl;
      cout << " subject : " << tempUnReq->info.subject << endl;
      cout << " status  : " << tempUnReq->info.currStatus << endl;
      cout << " tutor   : " << ((tempUnReq->info.currStatus > posted)? tempUnReq->info.match->name : "none") << endl << endl;
      
      tempUnReq = tempUnReq->next;
   }
   
   cout << endl <<  "-- First three matched requests --" << endl << endl;
   
   for (int i = 0; i < 3; i++)
   {
      processedReqs.addToTail( unprocessedReqs.pop() );
      processedReqs.getTail()->info.makeMatch(&tutorPool);
   }
   
   SLLNode<Request>* tempReq = processedReqs.getHead();
   while (tempReq != nullptr)
   {
      cout << " student : " << tempReq->info.quester.name << endl;
      cout << " subject : " << tempReq->info.subject << endl;
      cout << " status  : " << tempReq->info.currStatus << endl;
      cout << " tutor   : " << ((tempReq->info.currStatus > posted)? tempReq->info.match->name : "none") << endl << endl;
      
      tempReq = tempReq->next;
   }
   
   cout << endl <<  "-- All matched requests --" << endl << endl;
   
   for (int i = 3; i < 5; i++)
   {
      processedReqs.addToTail( unprocessedReqs.pop() );
      processedReqs.getTail()->info.makeMatch(&tutorPool);
   }
   
   tempReq = processedReqs.getHead();
   while (tempReq != nullptr)
   {
      cout << " student : " << tempReq->info.quester.name << endl;
      cout << " subject : " << tempReq->info.subject << endl;
      cout << " status  : " << tempReq->info.currStatus << endl;
      cout << " tutor   : " << ((tempReq->info.currStatus > posted)? tempReq->info.match->name : "none") << endl << endl;
      
      tempReq = tempReq->next;
   }
   
   cout << endl << "-- Close English and Programming requests --" << endl << endl;
   
   processedReqs.search("english")->info.complete(5);
   processedReqs.search("programming")->info.complete(5);
   
   tempReq = processedReqs.getHead();
   while (tempReq != nullptr)
   {
      cout << " student : " << tempReq->info.quester.name << endl;
      cout << " subject : " << tempReq->info.subject << endl;
      cout << " status  : " << tempReq->info.currStatus << endl;
      cout << " tutor   : " << ((tempReq->info.currStatus > posted)? tempReq->info.match->name : "none") << endl << endl;
      
      tempReq = tempReq->next;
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

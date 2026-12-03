#include <iostream>
#include <string>
#include "SLList.h"
#include "Priority_Q.h"   
#include "User_Management.h"
#include "Request.h"

int main()
{
   enum Status {posted, pending, matched, completed};
   enum UrgencyLevel {low, medium, high};
   
   Priority_Q<Tutor*> tutorPool;
   Priority_Q<Request*> unprocessedReqs;
   SLList<Request*> processedReqs;
   
   string KylesSubjects[3] = {"math", "english", "programming"};
   string BetterKylesSubjects[1] = {"math"};
   string MarysSubjects[2] = {"biology", "chemistry"};
   
   tutorPool.push(new Tutor("Kyle", "test@fake.jk", KylesSubjects, 3));
   
   tutorPool.push(new Tutor("Better Kyle", "test@faker.jk", BetterKylesSubjects, 1));
   tutorPool.getHead()->info->activeMatchCnt = 0;
   tutorPool.getHead()->info->openedMatchCnt = 10;
   tutorPool.getHead()->info->ratingSum = 50;
   tutorPool.quickSort();
   
   tutorPool.push(new Tutor("Mary", "fake@test.jk", MarysSubjects, 2));
   
   Student john("John", "stdnt@fake.jk");
   Student max("Max", "stdnt2@fake.jk");
   
   unprocessedReqs.push( new Request(&john, "history",     "test description", (Request::UrgencyLevel)(low)    ) ); 
   unprocessedReqs.push( new Request(&max,  "math",        "test description", (Request::UrgencyLevel)(medium) ) );
   unprocessedReqs.push( new Request(&john, "biology",     "test description", (Request::UrgencyLevel)(low)    ) );
   unprocessedReqs.push( new Request(&max,  "programming", "test description", (Request::UrgencyLevel)(medium) ) );
   unprocessedReqs.push( new Request(&john, "english",     "test description", (Request::UrgencyLevel)(high)   ) );
   
   cout << endl <<  "-- Initial requests --" << endl << endl;
   
   DLLNode<Request*>* tempUnReq = unprocessedReqs.getHead();
   while (tempUnReq != nullptr)
   {
      cout << " student : " << tempUnReq->info->quester->name << endl;
      cout << " subject : " << tempUnReq->info->subject << endl;
      cout << " desc.   : " << tempUnReq->info->desc << endl;
      cout << " status  : " << tempUnReq->info->currStatus << endl;
      cout << " tutor   : " << ((tempUnReq->info->currStatus > (Request::Status)(posted))? tempUnReq->info->match->name : "none") << endl << endl;
      
      tempUnReq = tempUnReq->next;
   }
   
   cout << endl <<  "-- First three processed requests --" << endl << endl;
   
   for (int i = 0; i < 3; i++)
   {
      processedReqs.addToTail( unprocessedReqs.pop() );
      processedReqs.getTail()->info->makeMatch(&tutorPool);
   }
   
   SLLNode<Request*>* tempReq = processedReqs.getHead();
   while (tempReq != nullptr)
   {
      cout << " student : " << tempReq->info->quester->name << endl;
      cout << " subject : " << tempReq->info->subject << endl;
      cout << " desc.   : " << tempReq->info->desc << endl;
      cout << " status  : " << tempReq->info->currStatus << endl;
      cout << " tutor   : " << ((tempReq->info->currStatus > (Request::Status)(posted))? tempReq->info->match->name : "none") << endl << endl;
      
      tempReq = tempReq->next;
   }
   
   cout << endl <<  "-- All processed requests --" << endl << endl;
   
   for (int i = 3; i < 5; i++)
   {
      processedReqs.addToTail( unprocessedReqs.pop() );
      processedReqs.getTail()->info->makeMatch(&tutorPool);
   }
   
   tempReq = processedReqs.getHead();
   while (tempReq != nullptr)
   {
      cout << " student : " << tempReq->info->quester->name << endl;
      cout << " subject : " << tempReq->info->subject << endl;
      cout << " desc.   : " << tempReq->info->desc << endl;
      cout << " status  : " << tempReq->info->currStatus << endl;
      cout << " tutor   : " << ((tempReq->info->currStatus > (Request::Status)(posted))? tempReq->info->match->name : "none") << endl << endl;
      
      tempReq = tempReq->next;
   }
   
   cout << endl <<  "-- All tutors accept all matches --" << endl << endl;
   
   tempReq = processedReqs.getHead();
   while (tempReq != nullptr)
   {
      //cout << "hi" << endl;
      if (tempReq->info->currStatus == (Request::Status)(pending))
      {
         tempReq->info->acceptProposal();
      }
      
      tempReq = tempReq->next;
   }
   
   tempReq = processedReqs.getHead();
   while (tempReq != nullptr)
   {
      cout << " student : " << tempReq->info->quester->name << endl;
      cout << " subject : " << tempReq->info->subject << endl;
      cout << " desc.   : " << tempReq->info->desc << endl;
      cout << " status  : " << tempReq->info->currStatus << endl;
      cout << " tutor   : " << ((tempReq->info->currStatus > (Request::Status)(posted))? tempReq->info->match->name : "none") << endl << endl;
      
      tempReq = tempReq->next;
   }
   
   cout << endl << "-- Close English and Programming requests --" << endl << endl;
   
   processedReqs.search("english")->info->complete(4);
   processedReqs.search("programming")->info->complete(5);
   
   tempReq = processedReqs.getHead();
   while (tempReq != nullptr)
   {
      cout << " student : " << tempReq->info->quester->name << endl;
      cout << " subject : " << tempReq->info->subject << endl;
      cout << " desc.   : " << tempReq->info->desc << endl;
      cout << " status  : " << tempReq->info->currStatus << endl;
      cout << " tutor   : " << ((tempReq->info->currStatus > (Request::Status)(posted))? tempReq->info->match->name : "none") << endl << endl;
      
      tempReq = tempReq->next;
   }
    
   cout << endl <<  "-- Tutor statistics --" << endl << endl;
   
   DLLNode<Tutor*>* temp = tutorPool.getHead();
   while (temp != nullptr)
   {
      cout << temp->info->name << "'s opened requests : " << temp->info->openedMatchCnt << endl;
      cout << temp->info->name << "'s active requests : " << temp->info->activeMatchCnt << endl;
      cout << temp->info->name << "'s average rating  : " << temp->info->aveRating() << endl;
      cout << temp->info->name << "'s completion rate : %" << temp->info->completionRate()*100.0 << endl;
      cout << temp->info->name << "'s score : " << temp->info->getScore() << endl << endl;
      
      temp = temp->next;
   }
   
   return 0;
}

#ifndef PRIORITY_Q_H
#define PRIORITY_Q_H

#include <iostream>
#include "DLList.h"

template <typename T>
class Priority_Q : public DLList<T>
{
private:
   
   void quickSort_in(DLLNode<T>* pivot, DLLNode<T>* max)
   {
      if (pivot == max) //if subset has size 1 or 0, do nothing
      {
         return;
      }
      
      DLLNode<T>* i = pivot;
      DLLNode<T>* j = max;
      T pivotInfo = pivot->info;
      
      
      //DEBUGthis->disp(); cout << endl;
      //DEBUGcout << pivotInfo << " " << max->info << endl;
      
      while (j->next != i )
      {
         while (i->info > pivotInfo && j->next != i && i != max)
         {
            i = i->next;
         }
         //DEBUGcout << i->info << "!   " << endl;
         while (j->info <= pivotInfo && j->next != i && j != pivot)
         {
            //DEBUGcout << "j: " << j->info << endl;
            j = j->prev;
         } 
         //DEBUGcout << j->info << endl;    
         //DEBUGcout << j->next;
         if (j->next == i)
         {
            //DEBUGcout << "cross" << endl << endl;
            quickSort_in(pivot, j);
            quickSort_in(i, max);
         }
         else if (i == j)
         {
            return;
         }
         else
         {
            this->swap(i,j);
            //DEBUGthis->disp(); cout << endl;
         }
      }
   }
   
   void bubbleHead()
   {
      if (this->head == this->tail)
      {
         return;
      }
      
      DLLNode<T>* compare = this->head;
      while (compare->info < compare->next->info && compare != this->tail)
      {
         this->swap(compare, compare->next);
         compare = compare->next;
      }
   }
   
public: 

   void quickSort()
   {
      quickSort_in(this->head,this->tail);
   }
   
   void push(T info)
   {
      this->addToHead(info);
      //DEBUGthis->disp(); cout << endl << endl;
      bubbleHead();
   }
   
};

/*
int main()
{
   Priority_Q<int> test;
   
   cout << endl;
   
   test.addToTail(5);
   test.addToHead(7);
   test.addToTail(9);
   test.addToTail(3);
   test.addToTail(6);
   test.disp(); cout << endl << endl;
   
   test.quickSort();
   test.disp(); cout << endl << endl;
   
   test.push(8);
   test.disp(); cout << endl << endl;

   return 0;
}
*/

#endif


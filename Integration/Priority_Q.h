#ifndef PRIORITY_Q_H
#define PRIORITY_Q_H

#include <type_traits>
#include <any>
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
      
      while (j->next != i ) //while not crossed over
      {
         if constexpr (is_pointer_v<T>)
         {
            while (*(i->info) > *pivotInfo && j->next != i && i != max) //while i has not found a value less than or equal to pivot  and  no crossover  and  i is in bounds
            {
               i = i->next;
            }
            while (*(j->info) <= *pivotInfo && j->next != i && j != pivot) //while j has not found a value greater than pivot  and  no crossover  and  j is in bounds
            {
               j = j->prev;
            }
         }
         else
         {
            while (i->info > pivotInfo && j->next != i && i != max) //while i has not found a value less than or equal to pivot  and  no crossover  and  i is in bounds
            {
               i = i->next;
            }
            while (j->info <= pivotInfo && j->next != i && j != pivot) //while j has not found a value greater than pivot  and  no crossover  and  j is in bounds
            {
               j = j->prev;
            }
         }
         
         if (j->next == i) //if crossover, sort subsets
         {
            quickSort_in(pivot, j);
            quickSort_in(i, max);
         }
         else if (i == j) //if i==j, then the subset is sorted
         {
            return;
         }
         else
         {
            this->swap(i,j);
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
      if constexpr (is_pointer_v<T>)
      {
         while (*(compare->info) < *(compare->next->info) && compare != this->tail)
         {
            this->swap(compare, compare->next);
            compare = compare->next;
         }
      }
      else
      {
         while (compare->info < compare->next->info && compare != this->tail)
         {
            this->swap(compare, compare->next);
            compare = compare->next;
         }
      }
   }
   
public: 

   void quickSort()
   {
      quickSort_in(this->head,this->tail);
   }
   
   //new values do not justify resorting the whole PQ - O(nlogn)
   //instead we can just bubble the value to its appropriate position - O(n)
   void push(T info)
   {
      this->addToHead(info);
      bubbleHead();
   }
   
   T pop()
   {
      T tempInfo = this->head->info;
      this->deleteFromHead();
      
      return tempInfo;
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


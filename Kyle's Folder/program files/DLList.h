#ifndef DLLIST_H
#define DLLIST_H

#include <iostream>

using namespace std;

template <typename T>
class DLList;

template <typename T>
class DLLNode
{
public:
    T info;
    DLLNode<T>* next = nullptr;
    DLLNode<T>* prev = nullptr;
    
    
    friend class DLList<T>;
    DLLNode()
    {
    }
    DLLNode(T info, DLLNode<T>* next, DLLNode<T>* prev)
    {
       this->info = info;
       this->next = next;
       this->prev = prev;
    }
    DLLNode(T info)
    {
       this->info = info;
    }
    ~DLLNode()
    {
    }
    DLLNode<T>* getNext() const
    {
        return next;
    }
};



template <typename T>
class DLList
{
protected:
    DLLNode<T>* head = nullptr;
    DLLNode<T>* tail = nullptr;
public:
    DLLNode<T>* getHead() const
    {
       return head;
    }

    DLLNode<T>* getTail() const
    {
       return tail;
    }

    void addToHead(const T info)
    {
       head = new DLLNode<T>(info, head, nullptr);
       if(head->next == nullptr)
       {
          tail = head;
       }
       else
       {
         head->next->prev = head;
       }
    }
    void addToTail(const T info)
    {
       tail = new DLLNode<T>(info, nullptr, tail);
       if(tail->prev == nullptr)
       {
          head = tail;
       }
       else
       {
         tail->prev->next = tail;
       }
    }

    T deleteFromHead()
    {
       DLLNode<T>* oldHead = head;
       T tempInfo;
    
       if (head == nullptr)
       {
          cout << "\n\nFailed to delete from head: no elements in list\n\n";
       }
       else
       {
          tempInfo = oldHead->info;
          
          if (head == tail)
          {
             head = nullptr;
             tail = nullptr;
          }
          else
          {
             head = oldHead->next;
             
             delete oldHead;
          }
       }
       
       return tempInfo;
       
    }
    
    T deleteFromTail()
    {
       T tempInfo;
       DLLNode<T>* beforeTail;
       
       if (head == nullptr)
       {
          cout << "\n\nFailed to delete from tail: no elements in list\n\n";
       }
       else 
       {
          tempInfo = tail->info;
          
          if (head == tail)
          {
             head = nullptr;
             tail = nullptr;
          }
          else
          {
             beforeTail = tail->prev;
             
             delete tail;
             
             tail = beforeTail;
             tail->next = nullptr;
          }
       }

       return tempInfo;
    }

    T deleteNode(const int index)
    {
       T tempInfo;
       if (index == 0)
       {
          deleteFromHead();
       }
       else
       {
          DLLNode<T>* toPop = head;
          DLLNode<T>* beforeToPop;
          DLLNode<T>* afterToPop;
          
          for(int i = 0; i < index; i++) //find the node at index n, as well as at indices n-1 & n+1
          {
             if(toPop == tail) //if, at any point, we find that toPop == tail, and we haven't reached n, abort
             {
                cout << "\n\nFailed to delete node at " << index << ": index out of bounds\n\n";
                return tempInfo;
             }
             
             toPop = head->next;
          }
          
          if (toPop == tail)
          {
             deleteFromTail();
          }
          else
          {
             tempInfo = toPop->info;
             
             beforeToPop = toPop->prev;
             afterToPop = toPop->next;
          
             beforeToPop->next = toPop->next;
             afterToPop->prev = toPop->prev;
             toPop->~DLLNode<T>();
          }
       }
       
       return tempInfo;
    }

   DLLNode<T>* search(const T compare) const
    {
       DLLNode<T>* searchPoint = head;
       while(searchPoint != nullptr)
       {
         //DEBUGcout << "    " << searchPoint->info << " " << compare;
          if(searchPoint->info == compare)
          {
            //DEBUGcout << ": match" << endl;
             return searchPoint;
          }
          //DEBUGcout << ": no match" << endl;
          searchPoint = searchPoint->next;
       }
       return nullptr;
    }

    bool isEqualTo(const DLList<T> compareTo) const
    {
        DLLNode<T>* tempCompare = head;
        DLLNode<T>* tempCompareTo = compareTo.getHead();

        if(tempCompare->info != tempCompareTo->info)
        {
            return false;
        }
        while(tempCompare->next != nullptr)
        {
            if(tempCompareTo->next == nullptr)
            {
                return false;
            }

            tempCompare = tempCompare->next;
            tempCompareTo = tempCompareTo->next;

            if(tempCompare->info != tempCompareTo->info)
            {
                return false;
            }
        }
        
        if (tempCompareTo->next != nullptr)
        {
            return false;
        }
        
        return true;
    }

   /*DEBUG
    void disp() const
    {
       DLLNode<T>* temp = head;
       while(temp != nullptr)
       {
          cout << temp->info << " ";
          //DEBUGcout << "is head? " << (temp == head) << " info: " << temp->info << " next: " << ((temp->next != nullptr)? temp->next->info : head->info) << ", ";
          temp = temp->next;
       }
    }
    */
    
    void swap(DLLNode<T>* a, DLLNode<T>* b)
    {
      //cout << a->info << "   " << b->info << endl; 
      T temp = a->info;
      a->info = b->info;
      b->info = temp;
      //cout << a->info << "   " << b->info << endl;
      
    /*
      a->next = b->next;
      b->next->prev = a;
      
      b->prev = a->prev;
      a->prev->next = b;
      
      b->next = a;
      a->prev = b;
      */
    }
};

/*
int main()
{
   DLList<int> test;
   
   test.addToTail(9);
   test.addToHead(10);
   test.addToTail(8);
   test.addToTail(7);
   
   test.disp(); cout << endl;
   
   cout << "did" << ( (test.search(10) == nullptr)? " not " : " " ) << "find 10" << endl;
   
   cout << test.deleteFromHead() << endl;
   test.disp(); cout << endl;
   
   cout << "did" << ( (test.search(10) == nullptr)? " not " : " " ) << "find 10" << endl;
   
   cout << test.deleteFromTail() << endl;
   test.disp(); cout << endl;
   
   cout << test.deleteFromHead() << endl;
   test.disp(); cout << endl;
   
   cout << test.deleteFromHead() << endl;
   test.disp(); cout << endl;
   
   test.addToTail(6);
   test.disp(); cout << endl;
   
   cout << test.deleteFromTail() << endl;
   test.disp(); cout << endl;
   
   cout << test.deleteFromHead() << endl;
   cout << test.deleteFromTail() << endl;

   return 0;
}
*/

#endif


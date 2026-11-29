#ifndef MAXHEAP_H
#define MAXHEAP_H

#include <iostream>
#include <cmath>
using namespace std;

template <typename T>
class MHNode
{
   public:
   T key;
   MHNode<T>* left = nullptr;
   MHNode<T>* right = nullptr;
   MHNode<T>* parent;
   
   MHNode(T key, MHNode<T>* parent)
   {
      this->key = key;
      this->parent = parent;
   }

};

template <typename T>
class Max_Heap
{
   private:
   
   MHNode<T>* root;
   
   int size = 0;
   
   void inorder_in(MHNode<T>* node)
   {
      //if left node not empty, run function on left sub-tree
      if ( node->left != nullptr )
      {
         inorder_in(node->left);
      }
      
      //print root of this sub-tree
      cout << node->key << "  ";
      
      //if right node not empty, run function on right sub-tree
      if ( node->right != nullptr )
      {
         inorder_in(node->right);
      }
   }
   
   void preorder_in(MHNode<T>* node)
   {
      //print root of this sub-tree
      cout << node->key << "  ";
      
      //if left node not empty, run function on left sub-tree
      if ( node->left != nullptr )
      {
         preorder_in(node->left);
      }
      
      //if right node not empty, run function on right sub-tree
      if ( node->right != nullptr )
      {
         preorder_in(node->right);
      }
   }
   
   void postorder_in(MHNode<T>* node)
   {   
      //if left node not empty, run function on left sub-tree
      if ( node->left != nullptr )
      {
         postorder_in(node->left);
      }
      
      //if right node not empty, run function on right sub-tree
      if ( node->right != nullptr )
      {
         postorder_in(node->right);
      }
      
      //print root of this sub-tree
      cout << node->key << "  ";
   }
   
   void swap(MHNode<T>* a, MHNode<T>* b)
   {
      T temp = a->key;
      a->key = b->key;
      b->key = temp;
   }
   
   void maxheapify(MHNode<T>* node)
   {
      if (node != this->root)
      {
         if (node->key > node->parent->key) //if max heap condition not satisfied, swap node with parent and check node against grand-parent
         {
            swap(node,node->parent);
            maxheapify(node->parent);
         }
      }
   }
   
   public:
   
   MHNode<T>* getRoot()
   {
      return root;
   }
   
   void insert(T key)
   {
      if(size == 0)
      {
         this->root = new MHNode<T>(key, nullptr);
      }
      else
      {
         MHNode<T>* temp = this->root;
         
         for (int i = log2(size + 1); i > 1; i--) //find parent of new node (this is effectively the binary representation method of finding the nth node of a tree)
         {
            if (  ( (size + 1) / (int)pow(2,i-1) ) % 2 == 0  )
            {
               temp = temp->left;
            }
            else
            {
               temp = temp->right;
            }
         }
         
         if ( (size + 1) % 2 == 0 )
         {
            //DEBUG: cout << "  l" << endl;
            temp->left = new MHNode<T>(key, temp);
            maxheapify(temp->left); //bubble up as necessary
         }
         else
         {
            //DEBUG: cout << "  r" << endl;
            temp->right = new MHNode<T>(key, temp);
            maxheapify(temp->right); //bubble up as necessary
         }
      }
      
      size++;
      
   }
   
   Max_Heap()
    {
        this->root = nullptr;
    }

    Max_Heap(T source)
    {
        this->root = nullptr;
        add(source);
    }

    Max_Heap(T* source, int len)
    {
        this->root = nullptr;

        for (int i = 0; i < len; i++)
        {
            this->insert(source[i]); //there is a maxheapify call within the insertion function
        }
        
        cout << endl << endl;
    }
   
   void inorder()
   {
      inorder_in(this->root);
   }
   
   void preorder()
   {
      preorder_in(this->root);
   }   

   void postorder()
   {
      postorder_in(this->root);
   }
   
   void erase(MHNode<T>* toDelete)
   {
      MHNode<T>* max = nullptr;
      bool lexists = toDelete->left != nullptr;
      bool rexists = toDelete->right != nullptr;
      
      //.411 << endl;
      
      if (lexists & rexists)
      {
         //.412 << endl;
         if (toDelete->left->key > toDelete->right->key) //if both l and r exist and l > r
         {
            max = toDelete->left;
         }
         else //if both l and r exist and l < r
         {
            max = toDelete->right;
         }
      }
      else if (lexists) //if only l exists
      {
         //.413 << endl;
         max = toDelete->left;
      }
      else if (rexists) //if only r exists
      {
         //.414 << endl;
         max = toDelete->right;
      }
      
      if (max == nullptr) //if neither l or r exist ( if current node is a leaf ) delete node and clear pointer to the node
      {
         //.415 << endl;
         if (toDelete == this->root)
         {
         }
         else if (toDelete == toDelete->parent->left)
         {
            toDelete->parent->left = nullptr;
         }
         else
         {
            toDelete->parent->right = nullptr;
         }
         //.4151 << endl;
         
         delete toDelete;
      }
      else //if l or r exist, swap current node with max(l,r)
      {
         //.416 << endl;
         //cout << toDelete->key << endl;
         // " << size << endl;
         swap(toDelete,max);
         //.4161 << endl;
         erase(max);
         //.417 << endl;
      }
   }
   
   T pop()
   {
      if (size == 0)
      {
         cout << "CRITICAL FAILURE: size == 0" << endl;
      }
      //.418 << endl;
      T temp = this->root->key;
      //.519 << endl;
      erase(this->root);
      
      size--;
      
      return temp;
   }
   
   int getSize()
   {
      return size;
   }
};

/* Test Code
int main()
{
   float bTree[] = {2.5, 10.0, 3.2, 5.6, 7.8, 10.2, 11.2, 9.8};
   
   Max_Heap myHeap(bTree, 8);
   myHeap.inorder();
   cout << endl;
   
   myHeap.pop();
   myHeap.inorder();
   cout << endl;
   
   myHeap.pop();
   myHeap.inorder();
   cout << endl;
   
   myHeap.pop();
   myHeap.inorder();
   cout << endl;
   myHeap.preorder();
   cout << endl;
   myHeap.postorder();
   cout << endl;
   
   return 0;
}
*/

#endif

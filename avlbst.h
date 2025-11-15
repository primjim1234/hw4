#ifndef AVLBST_H
#define AVLBST_H

#include <iostream>
#include <exception>
#include <cstdlib>
#include <cstdint>
#include <algorithm>
#include "bst.h"

struct KeyError { };

/**
* A special kind of node for an AVL tree, which adds the balance as a data member, plus
* other additional helper functions. You do NOT need to implement any functionality or
* add additional data members or helper functions.
*/
template <typename Key, typename Value>
class AVLNode : public Node<Key, Value>
{
public:
    // Constructor/destructor.
    AVLNode(const Key& key, const Value& value, AVLNode<Key, Value>* parent);
    virtual ~AVLNode();

    // Getter/setter for the node's height.
    int8_t getBalance () const;
    void setBalance (int8_t balance);
    void updateBalance(int8_t diff);

    // Getters for parent, left, and right. These need to be redefined since they
    // return pointers to AVLNodes - not plain Nodes. See the Node class in bst.h
    // for more information.
    virtual AVLNode<Key, Value>* getParent() const override;
    virtual AVLNode<Key, Value>* getLeft() const override;
    virtual AVLNode<Key, Value>* getRight() const override;



protected:
    int8_t balance_;    // effectively a signed char

};

/*
  -------------------------------------------------
  Begin implementations for the AVLNode class.
  -------------------------------------------------
*/

/**
* An explicit constructor to initialize the elements by calling the base class constructor
*/
template<class Key, class Value>
AVLNode<Key, Value>::AVLNode(const Key& key, const Value& value, AVLNode<Key, Value> *parent) :
    Node<Key, Value>(key, value, parent), balance_(0)
{

}

/**
* A destructor which does nothing.
*/
template<class Key, class Value>
AVLNode<Key, Value>::~AVLNode()
{

}

/**
* A getter for the balance of a AVLNode.
*/
template<class Key, class Value>
int8_t AVLNode<Key, Value>::getBalance() const
{
    return balance_;
}

/**
* A setter for the balance of a AVLNode.
*/
template<class Key, class Value>
void AVLNode<Key, Value>::setBalance(int8_t balance)
{
    balance_ = balance;
}

/**
* Adds diff to the balance of a AVLNode.
*/
template<class Key, class Value>
void AVLNode<Key, Value>::updateBalance(int8_t diff)
{
    balance_ += diff;
}

/**
* An overridden function for getting the parent since a static_cast is necessary to make sure
* that our node is a AVLNode.
*/
template<class Key, class Value>
AVLNode<Key, Value> *AVLNode<Key, Value>::getParent() const
{
    return static_cast<AVLNode<Key, Value>*>(this->parent_);
}

/**
* Overridden for the same reasons as above.
*/
template<class Key, class Value>
AVLNode<Key, Value> *AVLNode<Key, Value>::getLeft() const
{
    return static_cast<AVLNode<Key, Value>*>(this->left_);
}

/**
* Overridden for the same reasons as above.
*/
template<class Key, class Value>
AVLNode<Key, Value> *AVLNode<Key, Value>::getRight() const
{
    return static_cast<AVLNode<Key, Value>*>(this->right_);
}


/*
  -----------------------------------------------
  End implementations for the AVLNode class.
  -----------------------------------------------
*/


template <class Key, class Value>
class AVLTree : public BinarySearchTree<Key, Value>
{
public:
    virtual void insert (const std::pair<const Key, Value> &new_item); // TODO
    virtual void remove(const Key& key);  // TODO
protected:
    virtual void nodeSwap( AVLNode<Key,Value>* n1, AVLNode<Key,Value>* n2);

    
  void rotateLeft(AVLNode<Key,Value>* node);
  void rotateRight(AVLNode<Key,Value>* node);
  void insertFix(AVLNode<Key,Value>* parent, AVLNode<Key,Value>* child);
  void removeFix(AVLNode<Key,Value>* node, int diff);



};

/*
 * Recall: If key is already in the tree, you should 
 * overwrite the current value with the updated value.
 */
template<class Key, class Value>
void AVLTree<Key, Value>::insert (const std::pair<const Key, Value> &item)
{
  if(!this->root_) {
      this->root_ = new AVLNode<Key,Value>(item.first,item.second,NULL);
      return;
  }

  Node<Key,Value>* cur = this->root_;
  Node<Key,Value>* parent = NULL;

  while(cur) {
      parent = cur;
      if(item.first < cur->getKey()) cur = cur->getLeft();
      else if(item.first > cur->getKey()) cur = cur->getRight();
      else {
          cur->setValue(item.second);
          return;
      }
  }

  AVLNode<Key,Value>* node = new AVLNode<Key,Value>(
      item.first, item.second, (AVLNode<Key,Value>*)parent
  );

  if(item.first < parent->getKey()) parent->setLeft(node);
  else parent->setRight(node);

  AVLNode<Key,Value>* p = (AVLNode<Key,Value>*)parent;

  if(p->getBalance() == 1 || p->getBalance() == -1) {
      p->setBalance(0);
  }
  else {
      int diff = (node == p->getLeft() ? -1 : 1);
      p->setBalance(diff);
      insertFix(p, node);
  }
}

/*
 * Recall: The writeup specifies that if a node has 2 children you
 * should swap with the predecessor and then remove.
 */
template<class Key, class Value>
void AVLTree<Key, Value>::remove(const Key& key)
{
    AVLNode<Key,Value>* node =
        static_cast<AVLNode<Key,Value>*>(this->internalFind(key));
    if(node == nullptr) return;

    if(node->getLeft() != nullptr && node->getRight() != nullptr) {
        AVLNode<Key,Value>* pred =
            static_cast<AVLNode<Key,Value>*>(
                BinarySearchTree<Key,Value>::predecessor(node)
            );
        nodeSwap(node, pred);
    }

    AVLNode<Key,Value>* parent = node->getParent();
    AVLNode<Key,Value>* child =
        node->getLeft() ? node->getLeft() : node->getRight();
    int diff = 0;

    if(child != nullptr) {
        child->setParent(parent);
    }

    if(parent == nullptr) {
        this->root_ = child;
    }
    else {
        if(node == parent->getLeft()) {
            parent->setLeft(child);
            diff = 1;
        } else {
            parent->setRight(child);
            diff = -1;
        }
    }

    delete node;

    if(parent != nullptr) {
        removeFix(parent, diff);
    }
}

template<class Key, class Value>
void AVLTree<Key, Value>::nodeSwap( AVLNode<Key,Value>* n1, AVLNode<Key,Value>* n2)
{
    BinarySearchTree<Key, Value>::nodeSwap(n1, n2);
    int8_t tempB = n1->getBalance();
    n1->setBalance(n2->getBalance());
    n2->setBalance(tempB);
}


template<class Key, class Value>
void AVLTree<Key, Value>::rotateLeft(AVLNode<Key,Value>* node)
{
    AVLNode<Key,Value>* r = node->getRight();
    node->setRight(r->getLeft());
    if(r->getLeft()) r->getLeft()->setParent(node);

    r->setParent(node->getParent());
    if(!node->getParent()) this->root_ = r;
    else if(node == node->getParent()->getLeft()) node->getParent()->setLeft(r);
    else node->getParent()->setRight(r);

    r->setLeft(node);
    node->setParent(r);
}

template<class Key, class Value>
void AVLTree<Key, Value>::rotateRight(AVLNode<Key,Value>* node)
{
    AVLNode<Key,Value>* l = node->getLeft();
    node->setLeft(l->getRight());
    if(l->getRight()) l->getRight()->setParent(node);

    l->setParent(node->getParent());
    if(!node->getParent()) this->root_ = l;
    else if(node == node->getParent()->getLeft()) node->getParent()->setLeft(l);
    else node->getParent()->setRight(l);

    l->setRight(node);
    node->setParent(l);
}

template<class Key, class Value>
void AVLTree<Key, Value>::insertFix(AVLNode<Key,Value>* p, AVLNode<Key,Value>* n)
{
    if (p == nullptr || p->getParent() == nullptr) return;
    AVLNode<Key,Value>* g = p->getParent();

    if (p == g->getLeft()) {
        g->updateBalance(-1);

        if (g->getBalance() == 0) return;
        else if (g->getBalance() == -1) insertFix(g, p);
        else if (g->getBalance() == -2) {
            if (n == p->getLeft()) {
                p->setBalance(0);
                g->setBalance(0);
                rotateRight(g);
            }
            else {
                if (n->getBalance() == -1) {
                    p->setBalance(0);
                    g->setBalance(1);
                }
                else if (n->getBalance() == 1) {
                    p->setBalance(-1);
                    g->setBalance(0);
                }
                else {
                    p->setBalance(0);
                    g->setBalance(0);
                }
                n->setBalance(0);
                rotateLeft(p);
                rotateRight(g);
            }
        }
    }
    else {
        g->updateBalance(1);

        if (g->getBalance() == 0) return;
        else if (g->getBalance() == 1) insertFix(g, p);
        else if (g->getBalance() == 2) {
            if (n == p->getRight()) {
                p->setBalance(0);
                g->setBalance(0);
                rotateLeft(g);
            }
            else {
                if (n->getBalance() == 1) {
                    p->setBalance(0);
                    g->setBalance(-1);
                }
                else if (n->getBalance() == -1) {
                    p->setBalance(1);
                    g->setBalance(0);
                }
                else {
                    p->setBalance(0);
                    g->setBalance(0);
                }
                n->setBalance(0);
                rotateRight(p);
                rotateLeft(g);
            }
        }
    }
}


template<class Key, class Value>
void AVLTree<Key, Value>::removeFix(AVLNode<Key,Value>* n, int diff)
{
    if(n == nullptr) return;
    AVLNode<Key,Value>* p = n->getParent();
    int ndiff = 0;
    if(p != nullptr) {
        ndiff = (n == p->getLeft() ? 1 : -1);
    }

    if(diff == 1) { 
        if(n->getBalance() == -1) {
            n->setBalance(0);
            if(p) removeFix(p, ndiff);
        }
        else if(n->getBalance() == 0) {
            n->setBalance(1);
        }
        else {
            AVLNode<Key,Value>* c = n->getRight();
            if(c->getBalance() == 1) {
                rotateLeft(n);
                n->setBalance(0);
                c->setBalance(0);
                if(p) removeFix(p, ndiff);
            }
            else if(c->getBalance() == 0) {
                rotateLeft(n);
                n->setBalance(1);
                c->setBalance(-1);
            }
            else {
                AVLNode<Key,Value>* g = c->getLeft();
                rotateRight(c);
                rotateLeft(n);
                if(g->getBalance() == 1) {
                    n->setBalance(-1);
                    c->setBalance(0);
                }
                else if(g->getBalance() == 0) {
                    n->setBalance(0);
                    c->setBalance(0);
                }
                else {
                    n->setBalance(0);
                    c->setBalance(1);
                }
                g->setBalance(0);
                if(p) removeFix(p, ndiff);
            }
        }
    }
    else {
        if(n->getBalance() == 1) {
            n->setBalance(0);
            if(p) removeFix(p, ndiff);
        }
        else if(n->getBalance() == 0) {
            n->setBalance(-1);
        }
        else {
            AVLNode<Key,Value>* c = n->getLeft();
            if(c->getBalance() == -1) {
                rotateRight(n);
                n->setBalance(0);
                c->setBalance(0);
                if(p) removeFix(p, ndiff);
            }
            else if(c->getBalance() == 0) {
                rotateRight(n);
                n->setBalance(-1);
                c->setBalance(1);
            }
            else {
                AVLNode<Key,Value>* g = c->getRight();
                rotateLeft(c);
                rotateRight(n);
                if(g->getBalance() == -1) {
                    n->setBalance(1);
                    c->setBalance(0);
                }
                else if(g->getBalance() == 0) {
                    n->setBalance(0);
                    c->setBalance(0);
                }
                else {
                    n->setBalance(0);
                    c->setBalance(-1);
                }
                g->setBalance(0);
                if(p) removeFix(p, ndiff);
            }
        }
    }
}






#endif

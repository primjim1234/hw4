#ifndef RECCHECK
//if you want to add any #includes like <iostream> you must do them here (before the next endif)

#endif

#include "equal-paths.h"
using namespace std;


bool equalPathsHelper(Node* root, int& height)
{
  if(root == nullptr) {
    height = 0;
    return true;
  }

  if(root->left == nullptr && root->right == nullptr){
    height = 1;
    return true;
  }

  int leftH = 0, rightH = 0;
  bool leftOK = equalPathsHelper(root->left, leftH);
  bool rightOK = equalPathsHelper(root->right, rightH);

  if(!leftOK || !rightOK){
    return false;
  }
  if(root->left != nullptr && root->right == nullptr) {
    height = leftH + 1;
    return true;
  }
  if(root->left == nullptr && root-> right != nullptr){
    height = rightH + 1;
    return true;
  }
  if(leftH != rightH) {
    return false;
  }
  height = leftH + 1;
  return true;





}


bool equalPaths(Node * root)
{
  int height = 0;
  return equalPathsHelper(root, height);

}


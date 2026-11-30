#include<iostream>
#include<string>
#include<queue>
using namespace std;
template<class T>
class AVLNode
{
	public:
		T data;
		AVLNode<T>*left;
		AVLNode<T>*right;
		int height;
		AVLNode(T val){
			data=val;
			left=nullptr;
			right=nullptr;
			height=1;
		}
};
template<class T>
class AVL
{
	private:
		AVLNode<T>*root;
	public:
		AVL(){
			root=nullptr;
		}
		AVLNode<T>*rightRotate(AVLNode<T>*t){
			AVLNode<T>*temp_left=t->left;
			t->left=t->left->right;
			temp_left->right=t;
			return temp_left;
		}
		void rightRotate(){
			root=rightRotate(root);
		}
		AVLNode<T>*leftRotate(AVLNode<T>*t){
			AVLNode<T>*temp_right=t->right;
			t->right=temp_right->left;
			temp_right->left=t;
			return temp_right;
		}
		void leftRotate(){
			root=leftRotate(root);
		}
		T getHeight(AVLNode<T>*t){
			if(t==nullptr){
				return 0;
			}
			return t->height;
		}
		T getHeight(){
			return getHeight(root);
		}
		int balancefact(AVLNode<T>*t){
			if(t==nullptr){
				return 0;
			}
			return getHeight(t->left)-getHeight(t->right);
		}
		AVLNode<T>*rebalance(AVLNode<T>*t){
			int bf=balancefact(t);
			if(bf>1){
				int lbf=balancefact(t->left);
				if(lbf<0){
					t->left=leftRotate(t->left);
				}
					t=rightRotate(t);
			}
		    else if(bf<-1){
				int rbf=balancefact(t->right);
				if(rbf>0){
					t->right=rightRotate(t->right);
				}
					t=leftRotate(t);
				}
			return t;
		}
		AVLNode<T>*insert(AVLNode<T>*t,int val){
			if(t==nullptr){
			  return new AVLNode<T>(val);
			}
			if(val<t->data){
					t->left=insert(t->left,val);
				}
			 else if(val>t->data){
					t->right=insert(t->right,val);
			}
			else{
				return t;
			}
			t->height=1+max(getHeight(t->left),getHeight(t->right));
	     	return rebalance(t);
		}
		void insert(int val){
			root=insert(root,val);
		}
		void preOrder(AVLNode<T>*t){
			if(t==nullptr){
				return;
			}
			cout << t->data << " ";
			preOrder(t->left);
			preOrder(t->right);
		}
		void preOrder(){
			return preOrder(root);
		}
		void InOrder(AVLNode<T>*t){
			if(t==nullptr){
				return;
			}
			InOrder(t->left);
			cout << t->data << " ";
			InOrder(t->right);
		}
		void InOrder(){
			return InOrder(root);
		}
		void PostOrder(AVLNode<T>*t){
			if(t==nullptr){
				return;
			}
			PostOrder(t->left);
			PostOrder(t->right);
			cout << t->data << " ";
		}
		void PostOrder(){
			return PostOrder(root);
		}
		
		int findMin(AVLNode<T>*t){
			if(!t){
				return 0;
			}
			AVLNode<T>*curr=t;
			int min=curr->data;
			while(curr!=nullptr){
				if(curr->data<min){
					min=curr->data;
				}
				curr=curr->left;
			}
			return min;
		}
		
		void LevelOrder(AVLNode<T>*root){
			if(root==nullptr){
				return;
			}
			queue<AVLNode<T>*>q;
			q.push(root);
			while(!q.empty()){
				AVLNode<T>*temp=q.front();
				q.pop();
				cout << temp->data << " ";
				if(temp->left!=nullptr){
					q.push(temp->left);
				}
				if(temp->right!=nullptr){
					q.push(temp->right);
				}
			}
		}
		void LevelOrder(){
			return LevelOrder(root);
		}
		
		T findMin(){
			return findMin(root);
		}
		
		T findMax(AVLNode<T>*t){
			if(!t){
				return 0;
			}
			AVLNode<T>*curr=t;
			int max=curr->data;
			while(curr!=nullptr){
			  if(curr->data>max){
			  	max=curr->data;
			  }
			  curr=curr->right;
			}
			return max;
		}
		int findMax(){
			return findMax(root);
		}
		AVLNode<T>*remove(AVLNode<T>*t,int val){
			if(t==nullptr){
				return 0;
			}
			if(t->data>val){
				t->left=remove(t->left,val);
			}
			else if(t->data<val){
				t->right=remove(t->right,val);
			}
			else{
				if(t->left==nullptr && t->right==nullptr){
					delete t;
					return nullptr;
				}
				else if(t->left==nullptr){
					AVLNode<T>*temp=t->right;
					delete t;
					return temp;
				}
				else if(t->right==nullptr){
					AVLNode<T>*temp=t->left;
					delete t;
					return temp;
				}
				else{
					int temp=findMin(t->right);
					t->data=temp;
					t->right=remove(t->right,temp);
				}
			}
			t->height=1+max(getHeight(t->left),getHeight(t->right));
			return rebalance(t);
		}
		void remove(int val){
			root = remove(root,val);
		}
		
		bool Search(AVLNode<T>*t,T val){
			if(!t){
				return false;
			}
			if(t->data==val){
				return true;
			}
			else if(val<t->data){
				return Search(t->left,val);
			}
			else{
				return Search(t->right,val);
			}
		}
		bool Search(T val){
			return Search(root,val);
		}
		int countNodes(AVLNode<T>*t){
			if(!t){
				return 0;
			}
			return 1+countNodes(t->left)+countNodes(t->right);
		}
		int countNodes(){
			return countNodes(root);
		}
		
		bool isEmpty(AVLNode<T>*t){
			if(t==nullptr){
				return true;
			}
			return false;
		}
		bool isEmpty(){
			return isEmpty(root);
		}
		
		void remove(AVLNode<T>*t){
			if(t==nullptr){
				return;
			}
			remove(t->left);
			remove(t->right);
			delete t;
		}
	   ~AVL(){
			remove(root);
			root=nullptr;
		}
		
};
#endif
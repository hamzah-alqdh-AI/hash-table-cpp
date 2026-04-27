#include<iostream>
using namespace std;
struct tree
{
	string name;
	tree* right = NULL;
	tree* left = NULL;
};
struct doubl
{
	string name;
	doubl* prev = NULL;
	doubl* next = NULL;
};
struct node
{
	tree* root = NULL;
	doubl* head = NULL;
	doubl* tail = NULL;
	bool istree = false;
	int counter = 0;
};
class hasht
{
	int max = 100;
	int rehash = 0;
	node** arr = new node * [max];
	void matixinti(node** arr1)
	{
		for (int i = 0; i < max; i++)
		{
			arr1[i] = NULL;
		}
	}
	void inserttodouble(doubl*& head, doubl*& tail, string name)
	{
		doubl* newn = new doubl;
		newn->name = name;
		if (!head)
		{
			head = newn;
			tail = newn;
			return;
		}
		tail->next = newn;
		newn->prev = tail;
		tail = newn;
	}
	void deletfromdouble(doubl*& head, doubl*& tail, string name)
	{
		if (!head)
		{
			cout << "THIS NAME IS NOT THERE\n";
			return;
		}
		doubl* temp = head;
		if (name == head->name)
		{
			if (!head->next)
			{
				head = NULL;
				tail = NULL;
				delete temp;
				return;
			}
			head = head->next;
			head->prev = NULL;
			delete temp;
			return;
		}
		if (name == tail->name)
		{
			temp = tail;
			tail = tail->prev;
			tail->next = NULL;
			delete temp;
			return;
		}
		while (temp)
		{
			if (name == temp->name)
			{
				temp->prev->next = temp->next;
				temp->next->prev = temp->prev;
				delete temp;
				return;
			}
			temp = temp->next;
		}
		cout << "THIS NAME IS NOT THERE\n";
	}
	bool searchfromdouble(doubl*& head, string name)
	{
		if (!head)
			return false;
		doubl* temp = head;
		while (temp)
		{
			if (name == temp->name)
			{
				return true;
			}
			temp = temp->next;
		}
		return false;
	}
	void inserttotree(tree*& root, string name)
	{
		if(!root)
		{
			tree* newl = new tree;
			newl->name = name;
			root = newl;
			return;
		}
		if (name > root->name)
			inserttotree(root->right, name);
		else
			inserttotree(root->left, name);
	}
	bool searchfromtree(tree*& root, string name)
	{
		tree* temp = root;
		while (temp)
		{
			if (temp->name == name)
				return true;
			if (temp->name < name)
				temp = temp->right;
			else
				temp = temp->left;
		}
		return false;
	}
	void deletefromtree(tree*& root, string name)
	{
		if (!searchfromtree(root, name))
		{
			cout << "THIS NAME IS NOT THERE\n";
			return;
		}
		tree* temp = root;
		tree* prev = temp;
		while (temp)
		{
			if (temp->name == name)
				break;
			prev = temp;
			if (temp->name < name)
				temp = temp->right;
			else
				temp = temp->left;
		}
		if (!temp->right && !temp->left)
		{
			if (temp == root)
			{
				delete root;
				root = NULL;
				return;
			}
			if (temp->name > prev->name)
				prev->right = NULL;
			else
				prev->left = NULL;
			delete temp;
			return;
		}
		if (!temp->right || !temp->left)
		{
			if (temp == root)
			{
				if (root->right)
					root = root->right;
				else
					root = root->left;
				delete temp;
				return;
			}
			if (temp->name > prev->name)
			{
				if (temp->right)
					prev->right = temp->right;
				else
					prev->right = temp->left;
			}
			else
			{
				if (temp->right)
					prev->left = temp->right;
				else
					prev->left = temp->left;
			}
			delete temp;
			return;
		}
		tree* tempgo = temp->right;
		while (tempgo->left)
			tempgo = tempgo->left;
		tempgo->left = temp->left;
		if (temp == root)
		{
			root = root->right;
			delete temp;
			return;
		}
		if (temp == prev->right)
		{
			prev->right = temp->right;
			delete temp;
			return;
		}
		prev->left = temp->right;
		delete temp;
		return;
	}
	void coutdouble(doubl*& head)
	{
		doubl* temp = head;
		while (temp)
		{
			cout << temp->name << endl;
			temp = temp->next;
		}
	}
	void couttree(tree*& root)
	{
		cout << root->name << endl;
		if (root->right)
			couttree(root->right);
		if (root->left)
			couttree(root->left);
	}
	void coutt()
	{
		for (int i = 0; i < max; i++)
		{
			if (arr[i])
			{
				cout << "Index number " << i << " is ";
				if (arr[i]->counter <= 3)
				{
					cout << "double\n";
					coutdouble(arr[i]->head);
				}
				else
				{
					cout << "tree\n";
					couttree(arr[i]->root);
				}
			}
		}
	}
	void transfromDtoT(doubl*& head, doubl*& tail, tree*& root)
	{
		if (!head)
			return;
		doubl* temp = head;
		while (temp)
		{
			inserttotree(root, temp->name);
			doubl* ttemp = temp->next;
			delete temp;
			temp = ttemp;
		}
		head = NULL;
		tail = NULL;
	}
	void transfromTtoD(doubl*& head, doubl*& tail, tree*& root)
	{
		if (!root)
		{
			return;
		}
		inserttodouble(head, tail, root->name);
		if (root->left)
			transfromTtoD(head, tail, root->left);
		if(root->right)
			transfromTtoD(head, tail, root->right);
		
	}
	int findindex(string name)
	{
		int sum = 0;
		for (char ch : name)
		{
			sum += (int)ch;
		}
		if (rehash == 0)
		{
			return sum % max;
		}
		return sum % max;
	}
	void inserttohash(string name, node** arr1)
	{
		int f = findindex(name);
		if (!arr1[f])
			arr1[f] = new node;
		if (arr1[f]->counter == 3)
		{
			transfromDtoT(arr1[f]->head, arr1[f]->tail, arr1[f]->root);
		}
		if (arr1[f]->counter < 3)
		{
			inserttodouble(arr1[f]->head, arr1[f]->tail, name);
			arr1[f]->counter++;
			return;
		}
		inserttotree(arr1[f]->root, name);
		arr1[f]->counter++;
	}
	void deletetree(tree*& root)
	{
		if (!root)
			return;
		tree* tr = root->right;
		tree* tl = root->left;
		delete root;
		root = NULL;
		if (tr)
			deletetree(tr);
		if (tl)
			deletetree(tl);
	}
	void deletefromhash(string name)
	{
		int f = findindex(name);
		if (!arr[f])
			return;
		if (searchfromdouble(arr[f]->head, name))
		{
			deletfromdouble(arr[f]->head, arr[f]->tail, name);
			arr[f]->counter--;
		}
		
		if (searchfromtree(arr[f]->root, name))
		{
			deletefromtree(arr[f]->root, name);
			--arr[f]->counter;
		}
		if (arr[f]->counter == 3)
		{
			transfromTtoD(arr[f]->head, arr[f]->tail, arr[f]->root);
			deletetree(arr[f]->root);
			arr[f]->root = NULL;
		}
		if (arr[f]->counter == 0)
		{
			delete arr[f];
			arr[f] = NULL;
		}
	}
	void transoneindextree(tree*& root, node** newarr)
	{
		if (!root)
			return;
		inserttohash(root->name, newarr);
		tree* rr = root->right;
		tree* rl = root->left;
		delete root;
		if (rr)
			transoneindextree(rr, newarr);
		if (rl)
			transoneindextree(rl, newarr);
	}
	void transfertonewwarr(node** newarr)
	{
		for (int i = 0; i < max / 2; i++)
		{
			if(arr[i])
			{
				if (arr[i]->counter <= 3)
				{
					doubl* temp = arr[i]->head;
					while (temp)
					{
						inserttohash(temp->name, newarr);
						doubl* ttemp = temp;
						temp = temp->next;
						delete ttemp;
					}
				}
				else
				{
					transoneindextree(arr[i]->root, newarr);
				}
			}
		}
	}
	void dynamicarr()
	{
		max *= 2;
		node** newarr = new node * [max];
		matixinti(newarr);
		transfertonewwarr(newarr);
		delete[] arr;
		arr = newarr;
	}
	bool desdynamic()
	{
		int c = 0;
		for (int i = 0; i < max; i++)
		{
			if (arr[i])
			{
				if (arr[i]->counter > 7)
					return true;
				if (arr[i])
					c++;
			}
		}
		if (c > max / 2)
			return true;
		return false;
	}
	void insertname(string name)
	{
		if (desdynamic())
			dynamicarr();
		inserttohash(name, arr);
	}
public:
	void run()
	{
		matixinti(arr);
		insertname("abc");
		insertname("acb");
		insertname("bca");
		insertname("bac");
		deletefromhash("bca");
		deletefromhash("abc");
		insertname("bac");
		insertname("123");
		insertname("321");
		deletefromhash("123");
		deletefromhash("321");

		coutt();
		/*instertname("yz");
		instertname("xz");
		instertname("wz");
		instertname("vz");
		instertname("aaA");
		instertname("abA");
		instertname("acA");
		instertname("adA");
		instertname("aeA");*/
		//deletefromhash("hamzah");
	}
};
int main()
{
	hasht t;
	t.run();
}
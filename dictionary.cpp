
#include <iostream>
#include <string>
#include <fstream>
using namespace std;


//------- text file for storing data permenantly -------------


const string DICTIONARY_FILE = "dictionary.txt";

const string FAVOURITES_FILE = "favourites.txt";


//------------- singly LL for multiple meanings of a sinlge word --------


struct meaningN {
    string meaning;
    meaningN* next;
};


//------------ AVL tree for storing words of same pos ---------------------


struct dictionary {
    string word;
    meaningN* mean;
    dictionary* Lch;
    dictionary* Rch;
};


// -------------- multi LL for part of speech for word classification ---------------


struct wordClassification{
	string pos;
	dictionary* DicStart;
	wordClassification* nextPOS;
};
wordClassification* head = NULL;


// ---------------stack for tracking path of root to parent of inserting node--------------

dictionary* stackAVL[100];
int top=0;

void push(dictionary* node){
	stackAVL[top++] = node;
}

dictionary* pop(){
	return stackAVL[--top];
}


// ------------- dynamic stack to bookmark words ---------------------------------


struct bookmarkStack{
	string wo;
	meaningN* me;
	bookmarkStack *prev;
}
*topFav = NULL;


// ------------ queue for saving recently inserted or search words (history) ----------------


string queue[5];
int front = -1, rear = -1;
    

void dequeue() {
    
    front = (front + 1) % 5;		// increment front to add another value(overwrite)

}


void enqueue(string value) {
    if ((rear + 1) % 5 == front) {  
        dequeue();
    }
    
    if (front == -1) {
        front = 0;
    }
    rear = (rear + 1) % 5;
    queue[rear] = value;
}



// ======================================== HELPER FUNCTIONS ========================================================



// height for checking balance factor of nodes

int height(dictionary* node){
	if(node == NULL)	return -1;
	
	if(node->Lch ==NULL && node->Rch ==NULL)	return 0;
	
	int LHeight = 1 + height(node->Lch);
	int RHeight = 1 + height(node->Rch);
	
	return (LHeight > RHeight ? LHeight : RHeight);
}



// balancing node function for avl tree

dictionary* balance(dictionary* ubn, int bf, string inserted){

	if(bf > 0){								// left tree
		if (ubn->Lch == NULL) return ubn;	
		if(inserted < ubn->Lch->word){		// shift right
			dictionary* n = ubn->Lch;
			dictionary* t = ubn->Lch->Rch;
			ubn->Lch->Rch = ubn;
			ubn->Lch = t;
			
			return n;
		}
		else{									// dslr
			if (ubn->Lch->Rch == NULL) return ubn;
			
			dictionary* val = ubn->Lch->Rch;				// l
			dictionary* t = ubn->Lch->Rch->Lch;
			ubn->Lch->Rch->Lch = ubn->Lch;
			ubn->Lch->Rch = t;
			ubn->Lch = val;
			
			dictionary* temp = ubn->Lch->Rch;			// r
			ubn->Lch->Rch = ubn;
			ubn->Lch = temp;
			
			return val;
		}
	}
	
	else{									// right tree
		if (ubn->Rch == NULL) return ubn;
		if(inserted > ubn->Rch->word){		// shift left
			dictionary* n = ubn->Rch;
			dictionary* t = ubn->Rch->Lch;
			ubn->Rch->Lch = ubn;
			ubn->Rch = t;
			
			return n;
		}
		else{									// dsrl
			if (ubn->Rch->Lch == NULL) return ubn;
			dictionary* val = ubn->Rch->Lch;				// r
			dictionary* t = ubn->Rch->Lch->Rch;
			ubn->Rch->Lch->Rch = ubn->Rch;
			ubn->Rch->Lch = t;
			ubn->Rch = val;
			
			dictionary* temp = ubn->Rch->Lch;			// l
			ubn->Rch->Lch = ubn;
			ubn->Rch = temp;
			
			return val;
		}
	}

}



// avl balance function

dictionary* AVL(dictionary* root, string value){
	
	if(top == 0)	return root;				// when stack becomes empty it means all nodes are balanced.
	
	dictionary* unbalance = pop();				// parent pop from stack to check balance factor.
	int L = height(unbalance->Lch)+1;
	int R = height(unbalance->Rch)+1;
	int bf = L - R;						// balance factor calculate.
	
	if(bf >= -1 && bf <= 1){			// if node is balanced again call function for its parent till root or unbalance recieved.
		root = AVL(root, value);
	}
	
	else{
		
	if(unbalance == root){			// if unbalance node is root then no parent linking.
		
		root = balance(unbalance, bf, value);
	}
	
	else{								// when unblanace node is found and it is not root
		dictionary* parent = pop();
		
		if(parent->word > value){
			
			parent->Lch = balance(unbalance, bf, value);
		}
		else{
			
			parent->Rch = balance(unbalance, bf, value);
		}
	}
	top = 0;
}
	
	return root;
}



// return required  pos if exist otherwise create it and return

wordClassification* searchPOS(string woc){
	
	if(head!=NULL){
		
		wordClassification* temp = head;			// search pos if already exist so just return it
		wordClassification* prev = NULL;
		while(temp != NULL){
			if(temp->pos == woc)	return temp;
			prev = temp;
			temp = temp->nextPOS;
		}
		
		wordClassification* ptr = new wordClassification;		// it not exist so create it and return
    	ptr->pos = woc;
    	ptr->nextPOS = NULL;
    	ptr->DicStart = NULL;
    	prev->nextPOS = ptr;
    	return ptr;
	}
	
	wordClassification* ptr = new wordClassification;		// its the head of pos list creation
   	ptr->pos = woc;
   	ptr->nextPOS = NULL;
   	ptr->DicStart = NULL;
   	head = ptr;
   	return head;
}



// insert word into tree

dictionary* insertWord(dictionary* node, string wo, string me) {
	
    if (node == NULL) {							// when its null place to insert is recieved, create node and connect
        dictionary* temp = new dictionary;
        temp->word = wo;

        meaningN* m = new meaningN;
        m->meaning = me;
        m->next = NULL;
        temp->mean = m;

        temp->Lch = temp->Rch = NULL;
        
        return temp;
    }
									// compare string lexicographically (based on alphabetical order)
									
    if (wo > node->word){						// if word is greater(char by char a/c to ascii) goes right of tree
    	push(node);
    	node->Rch = insertWord(node->Rch, wo, me);
	}
        
    else{										// if word is smaller(char by char a/c to ascii) goes right of tree
    	push(node);
    	node->Lch = insertWord(node->Lch, wo, me);
	}
        
    return node;
}



// search word if exist and return its node

dictionary* searchWordForMultipleMean(dictionary* node, string tosearch) {
    if (node == NULL) return NULL;

    if (node->word == tosearch)
        return node;
    else if (tosearch > node->word)
        return searchWordForMultipleMean(node->Rch, tosearch);
    else
        return searchWordForMultipleMean(node->Lch, tosearch);
}



// inorder print

void printW(dictionary* t, int& i, bool flag) {
    if (t != NULL) {
        
        printW(t->Lch, i, flag);
        
        cout << i++ << ". " << t->word;
        if (flag) {
            meaningN* n = t->mean;
            while (n != NULL) {
                cout << "  =>  " << n->meaning;
                n = n->next;
            }
        }
        cout << endl;
        
        printW(t->Rch, i, flag);
    }
}



// count the number of words of same pos

void countWords(dictionary* t, int& i){
	if (t != NULL) {
        countWords(t->Lch, i);
        i++;
        countWords(t->Rch, i);
    }
}



// function to delete all words (avl tree) of a pos 

void deleteAll(dictionary* root) {	
    if (root == NULL) return;		// using postorder so start deletion of node from depth and root deletes at last
    deleteAll(root->Lch);
    deleteAll(root->Rch);
    delete root;
}



// find the node with minimum value in right sub tree of unbalance node and return it

dictionary* minvalue(dictionary* node, dictionary*& ptr) {
    if (node == NULL) return NULL;
    
    while (node->Lch != NULL) {
        ptr = node;
        node = node->Lch;
    }
    return node;
}



// search the node to be deleted and also set its parent and stack for balancing after deletion

dictionary* searchdelete(dictionary* node, string tosearch, dictionary*& ptr){
	
	if(node == NULL){
		return node;
	}
	
	if(node->word == tosearch){
		return node;
	}
	
	else if(tosearch > node->word){
		push(node);
	    ptr = node;
		return searchdelete(node->Rch, tosearch, ptr);
	}
	
	else{
		push(node);
	    ptr = node;
		return searchdelete(node->Lch, tosearch, ptr);
	}

}



//=====================================================================================================================



//=============================================== INSERT FUCNTIONS =======================================================



// Insert a word to the dictionary

void Insert() {
	top = 0;
    string woc, wordinp, meanings;
    cout<<"Enter part of speech : ";
    cin.ignore();
	getline(cin, woc);
    cout<<endl<< "Enter word: ";
    //cin.ignore();
	getline(cin, wordinp);

    
    // pos set............
    wordClassification* exist = searchPOS(woc);
    
    // word set............
    dictionary* temp = exist->DicStart;		// root of the tree of that pos
    
    dictionary* existWord = searchWordForMultipleMean(temp, wordinp);
    
    enqueue(wordinp);
    
    if (existWord) {
        cout << "Word already exists." << endl;
        return;
    }
    
    cout << "Enter meaning: ";
    //cin.ignore();
    getline(cin, meanings);
    
    exist->DicStart = insertWord(temp,wordinp,meanings);	// word insert
    
	exist->DicStart = AVL(exist->DicStart,wordinp);       	// balance the word
    
	
    cout << "Word inserted successfully" << endl;
}



// Add only a new part of speech

void newPOS(){
	string Pos;
	cout<<"Enter part of speech : ";
	cin.ignore();
	getline(cin, Pos);
	cout<<endl;
	
	wordClassification* t = head;
	
	while(t!=NULL){
		if(t->pos == Pos){
			cout<<Pos<<" part of speech already exists."<<endl;
			return;
		}
		t = t->nextPOS;
	}
	
	wordClassification* p = searchPOS(Pos);
	cout<<"Part of speech "<<p->pos<<" inserted successfully."<<endl;
}



// Insert multiple words at a time under same pos

void insertMultipleWords(){
	string woc, wordinp, meanings;
    cout<<"Enter part of speech : ";
    cin.ignore();
	getline(cin, woc);
    
    
    wordClassification* exist = searchPOS(woc);
    
    cout<<"To stop insertion enter 0 as word.";
    //cin.ignore();
    while(true){
    	
    	cout<<endl<< "Enter word: ";
		getline(cin, wordinp);
    	
    	if(wordinp == "0") break;
    	
    	enqueue(wordinp);
    	
    	dictionary* temp = exist->DicStart;	
    	dictionary* existWord = searchWordForMultipleMean(temp, wordinp);
    
   		if (existWord) {
        	cout << "Word already exists." << endl;
	        continue;
    	}
    
    	cout << "Enter meaning: ";
   		//cin.ignore();
   		getline(cin, meanings);
    
    	exist->DicStart = insertWord(temp,wordinp,meanings);	// word insert
    	exist->DicStart = AVL(exist->DicStart,wordinp);       	// balance the word
    
    	cout << "Word inserted successfully" << endl;
	
	}
    
}



// Add a meaning to an existing word

void multipleMeaning() {
    if (head == NULL) {
        cout << "Dictionary contains no words..." << endl;
        return;
    }
    
    string words, meanings;
    cout << "Enter word for new meaning: ";
    cin.ignore();
    getline(cin, words);
    
    dictionary* existWord = NULL;
    wordClassification* temp = head;
    while(temp!=NULL){
    	existWord = searchWordForMultipleMean(temp->DicStart, words);
    	if(existWord)	break;
    	temp = temp->nextPOS;
	}

    if (!existWord) {
        cout << endl << "Word not exist to write its meaning." << endl;
        return;
    }
    
    enqueue(words);

    cout << endl << "Enter new meaning: ";
    //cin.ignore();
    getline(cin, meanings);

    meaningN* m = new meaningN;
    m->meaning = meanings;
    m->next = NULL;
    
    if(existWord->mean == NULL){
    	existWord->mean = m;
	}
    else{
    	meaningN* t = existWord->mean;
    	while (t->next != NULL)
    	    t = t->next;
    	t->next = m;
	}

    cout << "Meaning inserted successfully" << endl;
}



//===================================================================================================================



//============================================= SEARCH FUNCTIONS ====================================================



// Search meanings of a word
void Search(){
    if (head == NULL) {
        cout << "Dictionary contains no words..." << endl;
        return;
    }

    string w, Pos;
    cout << "Enter part of speech of word: ";
    cin.ignore();
	getline(cin, Pos);
    
    wordClassification* temp = head;
    wordClassification* p = NULL;
    while(temp!=NULL){
    	if(temp->pos == Pos){
    		p = temp;	break;
		}
		temp = temp->nextPOS;
	}
	if(p==NULL){
		cout<<"Part of speech "<<Pos<<" not exists."<<endl;
		return;
	}
	
    cout << "Enter word to search meaning: ";
    //cin.ignore();
    getline(cin, w);

    dictionary* existWord = searchWordForMultipleMean(p->DicStart, w);

    if (!existWord) {
        cout << "Word not exist to find meaning." << endl;
        return;
    }
    
    enqueue(w);
    
    cout << "Meaning:" << endl;
    meaningN* t = existWord->mean;
    while (t != NULL) {
        cout << "=> " << t->meaning << endl;
        t = t->next;
    }
}



// Search part of speech of the given word

void searchPOSofWord(){
	
	if (head == NULL) {
        cout << "Dictionary contains no words..." << endl;
        return;
    }
    
	string words;
	cout<<"Enter word for pos : ";
	cin.ignore();
    getline(cin, words);
	
	wordClassification* temp = head;
	while(temp!=NULL){
		dictionary* existWord = searchWordForMultipleMean(temp->DicStart, words);
		if(existWord){
			enqueue(words);
			cout<<"Part of speech is : "<<temp->pos<<endl;
			return;
		} 
		temp = temp->nextPOS;
	}
	cout<<"Word not exist"<<endl;
	
}



//==================================================================================================================



//================================================= PRINT FUNCTIONS ================================================



// Print all words of all pos

void printWords() {
    if (head == NULL) {
        cout << "Dictionary contains no words..." << endl;
        return;
    }
    wordClassification* t = head;
    while(t!=NULL){
    	cout<<t->pos<<" : "<<endl;
    	int i = 1;
    	printW(t->DicStart, i, false);
    	cout<<endl;
    	t = t->nextPOS;
	}
    
}



// Print words of a specific part of speech

void printWordsOfPOS(){
	if (head == NULL) {
        cout << "Dictionary contains no words..." << endl;
        return;
    }
    string Pos;
    cout<<"Enter part of speech to print all words : ";
    cin.ignore();
	getline(cin, Pos);
    cout<<endl;
    wordClassification* t = head;
    while(t!=NULL){
    	if(t->pos == Pos){
    		cout<<t->pos<<" : "<<endl;
    		int i = 1;
    		printW(t->DicStart, i, true);
    		return;
		}
    	t = t->nextPOS;
	}
    cout<<Pos<<" not exists..."<<endl;
}



// Print full dictionary

void printDictionary() {
    if (head == NULL) {
        cout << "Dictionary contains no words..." << endl;
        return;
    }
    wordClassification* t = head;
    while(t!=NULL){
    	cout<<t->pos<<" : "<<endl;
    	int i = 1;
    	printW(t->DicStart, i, true);
    	cout<<endl;
    	t = t->nextPOS;
	}
    
}



// Print all parts of speech present in dictionary

void printPOS(){
	if (head == NULL) {
        cout << "Dictionary contains no words..." << endl;
        return;
    }
    cout<<"Parts of speech in dictionary are: "<<endl;
    wordClassification* t = head;
    while(t!=NULL){
    	cout<<" - "<<t->pos<<endl;
    	t = t->nextPOS;
	}
    
}



// Print number of words of same pos

void printNumOfWordsOfPOS(){
	if (head == NULL) {
        cout << "Dictionary contains no words..." << endl;
        return;
    }
    
    wordClassification* t = head;
    while(t!=NULL){
    	int i = 0;
    	countWords(t->DicStart, i);
   		cout<<t->pos<<" : "<<i<<" words"<<endl;
    	t = t->nextPOS;
	}
    
}



//=================================================================================================================



//=============================================== DELETE FUNCTIONS ================================================



// Delete a word from a pos

void deleteWord(){
	
	if (head == NULL) {
        cout << "Dictionary contains no words..." << endl;
        return;
    }
    top = 0;
	string Pos, wdel;
	cout<<"Enter pos of word to delete : ";
	cin.ignore();
	getline(cin, Pos);
	cout<<endl;
	
	wordClassification* temp = head;
    wordClassification* p = NULL;
    while(temp!=NULL){
    	if(temp->pos == Pos){
    		p = temp;	break;
		}
		temp = temp->nextPOS;
	}
	if(p==NULL){
		cout<<"Part of speech "<<Pos<<" not exists."<<endl;
		return;
	}
	if(p->DicStart == NULL){
		cout<<"POS have no words."<<endl;	return;
	}
	
	cout<<"Enter word to delete : ";
	//cin.ignore();
	getline(cin, wdel);
	cout<<endl;
	
	dictionary* parent = NULL;
	dictionary* node = searchdelete(p->DicStart,wdel,parent);
	
	if(node == NULL){
		cout<<"word not exists."<<endl;
		top = 0;
		return;
	}
	
if(node!= p->DicStart){

	//0 child
	if(node->Rch == NULL && node->Lch == NULL){
		
		if(parent->Lch == node)
			parent->Lch=NULL;
		else
			parent->Rch=NULL;
			
		delete node;
		cout<<"word deleted successfully"<<endl;
		
	}
	//2child
	else if(node->Rch != NULL && node->Lch != NULL){
		
		dictionary* par = NULL;
		dictionary* temp = minvalue(node->Rch,par);
		node->word = temp->word;
		node->mean = temp->mean;
		
		if(par!=NULL){					//have further childs
			if(temp->Rch!= NULL){
				par->Lch=temp->Rch;	//if min value have its child only right possible
			}
			else
				par->Lch=NULL;
		}
		else{							//only one rchild exist so directly swap value and free it
			if(temp->Rch!= NULL){
				node->Rch=temp->Rch;
			}
			else
				node->Rch=NULL;
		}
		
		delete temp;
		cout<<"word deleted successfully"<<endl;
		
	}
	//1 child
	else{
		if(node->Lch != NULL){
			if(parent->Lch == node)
				parent->Lch = node->Lch;
			else
				parent->Rch = node->Lch;
		}
		else{
			if(parent->Lch == node)
				parent->Lch = node->Rch;
			else
				parent->Rch = node->Rch;
		}
		
		delete node;
		cout<<"word deleted successfully"<<endl;
		
	}
	
	p->DicStart = AVL(p->DicStart, wdel);
	return;
	
}
else{
	
	if(!p->DicStart->Lch && !p->DicStart->Rch){
		dictionary* t = p->DicStart;
		p->DicStart = NULL;
		delete t;
		cout<<"word deleted successfully"<<endl;
		
	}
	else if(!p->DicStart->Lch || !p->DicStart->Rch){
		dictionary* t = p->DicStart;
		if(!p->DicStart->Lch)
			p->DicStart = p->DicStart->Rch;
		else
			p->DicStart = p->DicStart->Lch;
		delete t;
		cout<<"word deleted successfully"<<endl;
		
	}
	else{
		dictionary* par = NULL;
		dictionary* temp = minvalue(p->DicStart->Rch,par);
		p->DicStart->word = temp->word;
		p->DicStart->mean = temp->mean;
		if(par!=NULL){					//have further childs
			if(temp->Rch!= NULL){
				par->Lch = temp->Rch;	//if min value have its child
			}
			else
				par->Lch=NULL;
		}
		else{							//only one rchild exist so directly swap value and free it
			if(temp->Rch!= NULL)
				p->DicStart->Rch=temp->Rch;
			else
				p->DicStart->Rch=NULL;
		}
		delete temp;
		cout<<"word deleted successfully"<<endl;
		
	}
	
	p->DicStart = AVL(p->DicStart, wdel);
		
}

}



// Delete all words of a specific pos

void deleteWordsOfPOS(){
	
	if (head == NULL) {
        cout << "Dictionary contains no words..." << endl;
        return;
    }
    
	string Pos;
	cout<<"Enter pos of word to delete : ";
	cin.ignore();
	getline(cin, Pos);
	cout<<endl;
	
	wordClassification* t = head;
	while (t != NULL) {
    	if (t->pos == Pos) {
    		if(t->DicStart == NULL){
    			cout<<"POS already have no words."<<endl;
    			return;
			}
        	deleteAll(t->DicStart); // Deletes all nodes under this POS
        	t->DicStart = NULL;
        	cout << "All words deleted successfully.\n";
        	return;
    	}
    	t = t->nextPOS;
	}
	
	cout<<"POS not exists."<<endl;

}



// Delete meaning of a word

void deleteMeanOfWord(){
	
	if (head == NULL) {
        cout << "Dictionary contains no words..." << endl;
        return;
    }
    
	string Pos,words,meanings;
	
	cout<<"Enter pos of word : ";
	cin.ignore();
	getline(cin, Pos);
	cout<<endl;
	
	wordClassification* temp = head;
    wordClassification* p = NULL;
    while(temp!=NULL){
    	if(temp->pos == Pos){
    		p = temp;	break;
		}
		temp = temp->nextPOS;
	}
	if(p==NULL){
		cout<<"Part of speech "<<Pos<<" not exists."<<endl;
		return;
	}
	if(p->DicStart == NULL){
		cout<<"POS have no words."<<endl;
		return;
	}
	
	cout<<"Enter word to delete : ";
	//cin.ignore();
	getline(cin, words);
	cout<<endl;
	
	dictionary* exist = searchWordForMultipleMean(p->DicStart, words);
	if(!exist){
		cout<<"Word not exist to delete meaning."<<endl;
		return;
	}
	
	cout<<"Enter meaning to delete : ";
	getline(cin, meanings);
	cout<<endl;
	
	if(exist->mean->meaning == meanings){
		meaningN* temp = exist->mean;
		if(exist->mean->next != NULL)
			exist->mean = exist->mean->next;
		else
			exist->mean = NULL;
		
		delete temp;
		cout<<"Meaning deleted successfully."<<endl;
		return;
	}
	else{
		meaningN* prev = exist->mean;
		meaningN* cur = exist->mean->next;
		while(cur != NULL){
			if(cur->meaning == meanings){
				prev->next = cur->next;
				delete cur;
				cout<<"Meaning deleted successfully."<<endl;
				return;
			}
			prev = prev->next;
			cur = cur->next;
		}
		cout<<"Meaning not match."<<endl;
	}	
	
}



// Delete the whole dictionary

void deleteWholeDictionary() {
	
    if (head == NULL) {
        cout << "Dictionary is already empty..." << endl;
        return;
    }

    wordClassification* t = head;
    
    while (t != NULL) {
    	
        wordClassification* s = t;
        t = t->nextPOS; 
        deleteAll(s->DicStart);        
        delete s;           
	
    }

    head = NULL;
    cout << "Dictionary data deleted successfully." << endl;
    cout << "Dictionary is empty now..." << endl;
}



//=================================================================================================================



//============================================= RECENT WORDS PRINT FUNCTION =======================================



void recentWords(){
	
    if (front == -1) {
        cout << "No words recently inserted or searched..." << endl;
        return;
    }
    
    string arr[5];
    int count = 0;
    int i = front;
    
    while (true) {
    	
        arr[count++] = queue[i];
        if (i == rear) break;
        i = (i + 1) % 5;
    
	}

    cout<<"Recently inserted or serached words : "<<endl;
    
    for (int j = count - 1; j >= 0; j--) {
        cout << "-> " << arr[j] << endl;
    }

}



//================================================================================================================



//====================================== BOOKMARK WORDS FUNCTION =================================================



// add a word to favourites

void addToFav(){
	
	if (head == NULL) {
        cout << "Dictionary have no words..." << endl;
        return;
    }
	
	string words;
	cout<<"Enter word to add to favourites : ";
	cin.ignore(); 
	getline(cin, words);
	
	wordClassification* temp = head;
	dictionary* existWord = NULL;
	while(temp!=NULL){
		existWord = searchWordForMultipleMean(temp->DicStart, words);
		if(existWord){
			enqueue(words);
			break;
		} 
		temp = temp->nextPOS;
	}
	if(existWord == NULL){
		cout<<"Word not exists."<<endl;
		return;
	}
	
	bookmarkStack* t = new bookmarkStack;
	t->wo = words;
	t->me = existWord->mean;
	t->prev = NULL;
	
	if(topFav == NULL){
		topFav = t;
		cout<<"Added to favourotes successfully."<<endl;
		return;
	}
	else{
		t->prev = topFav;
		topFav = t;
		cout<<"Added to favourotes successfully."<<endl;
		return;
	}
}



// Remove a word from favourites

void removeWordFav(){
	
	if(!topFav){
		cout<<"Favourites list is empty."<<endl;
		return;
	}
	
	string words;
	cout<<"Enter word to remove from favourites : ";
	cin.ignore(); 
	getline(cin, words);
	
	
	if(topFav->wo == words){
		bookmarkStack* temp = topFav;
		topFav = topFav->prev;
		delete temp;
		cout<<"Word removed successfully from favourites."<<endl;
		return;
	}
	else{
		bookmarkStack* pr = topFav;
		bookmarkStack* cur = topFav->prev;
		while(cur != NULL){
			if(cur->wo == words){
				pr->prev = cur->prev;
				delete cur;
				cout<<"Word removed successfully from favourites."<<endl;
				return;
			}
			pr = pr->prev;
			cur = cur->prev;
		}
		cout<<"Word not found in favourites."<<endl;
	}	
	
}



// Print favourite words list

void printFavourites(){
	if(!topFav){
		cout<<"Favourites list is empty."<<endl;
		return;
	}
	bookmarkStack* temp = topFav;
	cout<<"Favourite words list : "<<endl;
	while(temp!=NULL){
		cout<<"- "<<temp->wo<<"  ->  ";
		meaningN* meanings = temp->me;
		while(meanings != NULL){
			cout<<meanings->meaning;
			if(meanings->next != NULL) cout<<"  /  ";
			meanings = meanings->next;
		}
		cout<<endl;
		temp = temp->prev;
	}
	cout<<endl;
}



//=================================================================================================================



//============================================== FILE HANDLING ====================================================



// Add meaning from file (no print)
void updateMeaningFromFile(dictionary* wordNode, const string& meanings) {
    meaningN* m = new meaningN;
    m->meaning = meanings;
    m->next = NULL;

    meaningN* t = wordNode->mean;
    while (t->next != NULL)
        t = t->next;
    t->next = m;
}


// Load from file
void loadFromFile() {
    ifstream inFile(DICTIONARY_FILE.c_str());
    if (!inFile) return;

    string line, pos = "", word, meaning;
    wordClassification* currentPOS = NULL;

    while (getline(inFile, line)) {
        if (line.empty()) continue;

        if (line[0] == '@') {
            pos = line.substr(1);
            currentPOS = searchPOS(pos);
        } else {
            word = line;
            dictionary* found = searchWordForMultipleMean(currentPOS->DicStart, word);

            getline(inFile, meaning);
            if (!found) {
                currentPOS->DicStart = insertWord(currentPOS->DicStart, word, meaning);
                found = searchWordForMultipleMean(currentPOS->DicStart, word);
            } else {
                updateMeaningFromFile(found, meaning);
            }

            while (getline(inFile, meaning) && meaning != "#") {
                updateMeaningFromFile(found, meaning);
            }
        }
    }

    inFile.close();
}


// Save dictionary to file
void saveToFile(dictionary* node, ofstream& outFile) {
    if (!node) return;

    saveToFile(node->Lch, outFile);

    outFile << node->word << endl;
    meaningN* m = node->mean;
    while (m) {
        outFile << m->meaning << endl;
        m = m->next;
    }
    outFile << "#" << endl;

    saveToFile(node->Rch, outFile);
}


// Save everything
void saveAllToFile() {
    ofstream outFile(DICTIONARY_FILE.c_str());
    if (!outFile) {
        cout << "Error saving file!" << endl;
        return;
    }

    wordClassification* t = head;
    while (t != NULL) {
        outFile << "@" << t->pos << endl;
        saveToFile(t->DicStart, outFile);
        t = t->nextPOS;
    }

    outFile.close();
}


// ----------- favourite word list file handling ---------


// Load favourites from file to stack

void loadFavouritesFromFile() {
    ifstream inFile(FAVOURITES_FILE.c_str());
    if (!inFile) return;

    string line, word, meaning;
    while (getline(inFile, line)) {
        if (line.empty()) continue;

        word = line;
        bookmarkStack* newFav = new bookmarkStack;
        newFav->wo = word;
        newFav->me = NULL;
        newFav->prev = NULL;

        meaningN* headMean = NULL;
        meaningN* lastMean = NULL;

        while (getline(inFile, meaning) && meaning != "#") {
            meaningN* m = new meaningN;
            m->meaning = meaning;
            m->next = NULL;

            if (headMean == NULL) {
                headMean = m;
                lastMean = m;
            } else {
                lastMean->next = m;
                lastMean = m;
            }
        }

        newFav->me = headMean;
        newFav->prev = topFav;
        topFav = newFav;
    }

    inFile.close();
}



// Save favourite words list to file

void saveFavouritesToFile() {
    ofstream outFile(FAVOURITES_FILE.c_str());
    if (!outFile) {
        cout << "Error saving favourites!" << endl;
        return;
    }

    bookmarkStack* temp = topFav;
    while (temp != NULL) {
        outFile << temp->wo << endl;
        meaningN* m = temp->me;
        while (m != NULL) {
            outFile << m->meaning << endl;
            m = m->next;
        }
        outFile << "#" << endl;
        temp = temp->prev;
    }

    outFile.close();
}



//================================================================================================================



//~~~~~~ MAIN ~~~~~~~

int main() {
	
    loadFromFile();		// load all data from file to program
    
    loadFavouritesFromFile();		// load all words from file to stack of favourite
    
    
    cout << "==============================================" <<endl;
    cout << "==============================================" <<endl;
    cout << "=                                            =" <<endl;
    cout << "=           MY DICTIONARY ORGANIZER          =" << endl;
    cout << "=                                            =" <<endl;
    cout << "==============================================" <<endl;
    cout << "==============================================" <<endl;
    cout<<endl;
    
    int choice;
    while (true) {
        cout << endl;
        cout << "---------------- MAIN MENU -----------------" << endl;
        cout << "1. Insert" << endl;
        cout << "2. Search" << endl;
        cout << "3. Display dictionary" << endl;
        cout << "4. Delete" << endl;
        cout << "5. View most recent searched or inserted words" << endl;
        cout << "6. Favourites / Bookmarks words"<<endl;
        cout << "7. Exit program"<<endl;
        cout << "--------------------------------------------" << endl;
        cout << "Enter choice: ";
        cin >> choice;
	
	if(choice == 7){
		int ch;
		cout<<endl<<"...........EXIT PROGRAM..........."<<endl;
       	cout<<"1. Save and exit"<<endl;
  		cout<<"2. Don't save and exit"<<endl;
   		cout<<"...................................."<<endl;
   		cout<<"Select option: ";
      	cin>>ch;
       	cout<<endl;
   		switch(ch){
   			case 1: {
   				saveAllToFile();
   				saveFavouritesToFile();
   				cout << "Changes saved!"<<endl;
       			cout << "Program exit..." << endl;
				break;
			}
        	case 2: {
        		cout << "Program exits..." << endl;
				break;
			}
        	default: cout<<"invalid option"<<endl; break;
		}
		
		break;
	}
	
        switch(choice){
        	
        	int ch;
        	
        	case 1: {
        		cout<<endl<<"...........INSERT..........."<<endl;
        		cout<<"1. Insert a word"<<endl;
        		cout<<"2. Insert new part of speech only"<<endl;
        		cout<<"3. Insert multiple words under same POS"<<endl;
        		cout<<"4. Insert another/multiple meaning of a word"<<endl;
        		cout<<"...................................."<<endl;
        		cout<<"Select option: ";
        		cin>>ch;
        		cout<<endl;
        		switch(ch){
        			case 1: Insert(); break;
        			case 2: newPOS(); break;
        			case 3: insertMultipleWords(); break;
        			case 4: multipleMeaning(); break;
        			default: cout<<"invalid option"<<endl; break;
				}
				break;
			}
			
			case 2: {
				cout<<endl<<".............SEARCH............."<<endl;
        		cout<<"1. Search meaning of a word"<<endl;
        		cout<<"2. Search pos of a word"<<endl;
        		cout<<"...................................."<<endl;
        		cout<<"Select option: ";
        		cin>>ch;
        		cout<<endl;
        		switch(ch){
        			case 1: Search(); break;
        			case 2: searchPOSofWord(); break;
        			default: cout<<"invalid option"<<endl; break;
				}
				break;
			}
			
			case 3: {
				cout<<endl<<"...........PRINT..........."<<endl;
        		cout<<"1. Print whole dictionary"<<endl;
        		cout<<"2. Print words of a pos"<<endl;
        		cout<<"3. Print all words of dictionary"<<endl;
        		cout<<"4. Print all pos"<<endl;
        		cout<<"5. Print number of words of pos"<<endl;
        		cout<<"...................................."<<endl;
        		cout<<"Select option: ";
        		cin>>ch;
        		cout<<endl;
        		switch(ch){
        			case 1: printDictionary(); break;
        			case 2: printWordsOfPOS(); break;
        			case 3: printWords(); break;
        			case 4: printPOS(); break;
        			case 5: printNumOfWordsOfPOS(); break;
        			default: cout<<"invalid option"<<endl; break;
				}
				break;
			}
			
			case 4: {
				cout<<endl<<"...........DELETE..........."<<endl;
        		cout<<"1. Delete whole dictionary"<<endl;
        		cout<<"2. Delete words of a pos"<<endl;
        		cout<<"3. Delete a word"<<endl;
        		cout<<"4. Delete meaning of a word"<<endl;
        		cout<<"...................................."<<endl;
        		cout<<"Select option: ";
        		cin>>ch;
        		cout<<endl;
        		switch(ch){
        			case 1: deleteWholeDictionary(); break;
        			case 2: deleteWordsOfPOS(); break;
        			case 3: deleteWord(); break;
        			case 4: deleteMeanOfWord(); break;
        			default: cout<<"invalid option"<<endl; break;
				}
				break;
			}
			
			case 5: {
				cout<<endl<<"...........Recent Words..........."<<endl<<endl;
				recentWords();
				break;
			}
			
			case 6: {
				cout<<endl<<"...........Favourites..........."<<endl;
        		cout<<"1. Add word to favourites"<<endl;
        		cout<<"2. Remove word to favourites"<<endl;
        		cout<<"3. Print favourite words list"<<endl;
        		cout<<"...................................."<<endl;
        		cout<<"Select option: ";
        		cin>>ch;
        		cout<<endl;
        		switch(ch){
        			case 1: addToFav(); break;
        			case 2: removeWordFav(); break;
        			case 3: printFavourites(); break;
        			default: cout<<"invalid option"<<endl; break;
				}
				break;
			}
			
			default: cout << "Invalid input..." << endl; break;	
		}
		
    }

    return 0;
}


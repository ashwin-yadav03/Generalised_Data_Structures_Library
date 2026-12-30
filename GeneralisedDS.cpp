#include<iostream>
using namespace std;

#pragma pack(1)

template <class T>
struct Snode
{
    T data;
    struct Snode<T> *next;
};

template <class T>
struct Dnode
{
    T data;
    struct Dnode<T> *next;
    struct Dnode<T> *prev;
};

template <class T>
class SinglyLL
{
    public:
        struct Snode<T> *first;
        int iCount;

        SinglyLL()
        {
            cout<<"Object of SinglyLL gets Created Successfully\n";
            first = NULL;
            iCount = 0;
        }

        void InsertFirst(T iNo)
        {
            struct Snode<T> *newn = NULL;

            newn = new Snode<T>;
            newn->data = iNo;
            newn->next = NULL;

            if(first == NULL)
            {
                first = newn;
            }
            else
            {
                newn->next = first;
                first = newn;
            }

            iCount++;
        }

        void InsertLast(T iNo)
        {
            struct Snode<T> *newn = NULL;
            struct Snode<T> *temp = NULL;

            newn = new Snode<T>;
            newn->data = iNo;
            newn->next = NULL;

            if(first == NULL)
            {
                first = newn;
            }
            else
            {
                temp = first;

                while(temp->next != NULL)
                {
                    temp = temp->next;
                }

                temp->next = newn;
            }

            iCount++;
        }

        void InsertAtPos(T iNo, int iPos)
        {
            struct Snode<T> *newn = NULL;
            struct Snode<T> *temp = NULL;

            int i = 0;

            if((iPos < 1) || (iPos > iCount+1))
            {
                cout<<"Invalid Position\n";
                return;
            }

            if(iPos == 1)
            {
                InsertFirst(iNo);
            }
            else if(iPos == iCount+1)
            {
                InsertLast(iNo);
            }
            else
            {
                temp = first;

                newn = new Snode<T>;

                newn->data = iNo;
                newn->next = NULL;

                for(i = 1; i < iPos-1; i++)
                {
                    temp = temp->next;
                }

                newn->next = temp->next;
                temp->next = newn;

                iCount++;
            }
        }

        void DeleteFirst()
        {
            struct Snode<T> *temp = NULL;

            if(first == NULL)
            {
                return;
            }
            else if(first->next == NULL)
            {
                delete first;
                first = NULL;
            }
            else
            {
                temp = first;

                first = first->next;
                delete temp;
            }

            iCount--;
        }

        void DeleteLast()
        {
            struct Snode<T> *temp = NULL;

            if(first == NULL)
            {
                return;
            }
            else if(first->next == NULL)
            {
                delete first;
                first = NULL;
            }
            else
            {
                temp = first;

                while(temp->next->next != NULL)
                {
                    temp = temp->next;
                }

                delete temp->next;

                temp->next = NULL;
            }

            iCount--;
        }

        void DeleteAtPos(int iPos)
        {
            struct Snode<T> *temp = NULL;
            struct Snode<T> *target = NULL;

            int i = 0;

            if((iPos < 1) || (iPos > iCount))
            {
                cout<<"Invalid Position\n";
                return;
            }

            if(iPos == 1)
            {
                DeleteFirst();
            }
            else if(iPos == iCount)
            {
                DeleteLast();
            }
            else
            {
                temp = first;

                for(i = 1; i < iPos-1; i++)
                {
                    temp = temp->next;
                }

                target = temp->next;

                temp->next = temp->next->next;

                delete target;

                iCount--;
            }
        }

        void Display()
        {
            struct Snode<T> *temp = NULL;

            temp = first;

            while(temp != NULL)
            {
                cout<<"| "<<temp->data<<" | -> ";
                temp = temp->next;
            }

            cout<<"NULL\n";
        }

        int Count()
        {
            return iCount;
        }
};

template <class T>
class SinglyCL
{
    private:
        struct Snode<T> *first;
        struct Snode<T> *last;
        int iCount;

    public:
        SinglyCL();

        void InsertFirst(T no);
        void InsertLast(T no);
        void DeleteFirst();
        void DeleteLast();
        void Display();
        int Count();
        void DeleteAtPos(int pos);
        void InsertAtPos(T no, int pos);
};

template <class T>
SinglyCL<T>::SinglyCL()
{
    cout<<"Inside constructor of SinglyCL\n";

    this->first = NULL;
    this->last = NULL;
    this->iCount = 0;
}

template <class T>
void SinglyCL<T>::InsertFirst(T no)
{
    struct Snode<T> *newn = NULL;

    newn = new Snode<T>;

    newn->data = no;
    newn->next = NULL;

    if(this->first == NULL && this->last == NULL)
    {
        this->first = newn;
        this->last = newn;
    }
    else
    {
        newn->next = this->first;
        this->first = newn;
    }

    this->last->next = this->first;

    this->iCount++;
}

template <class T>
void SinglyCL<T>::InsertLast(T no)
{
    struct Snode<T> *newn = NULL;

    newn = new Snode<T>;

    newn->data = no;
    newn->next = NULL;

    if(this->first == NULL && this->last == NULL)
    {
        this->first = newn;
        this->last = newn;
    }
    else
    {
        this->last->next = newn;
        this->last = newn;
    }

    this->last->next = this->first;

    this->iCount++;
}

template <class T>
void SinglyCL<T>::DeleteFirst()
{
    struct Snode<T> *temp = NULL;

    if(this->first == NULL && this->last == NULL)
    {
        return;
    }
    else if(this->first == this->last)
    {
        delete this->first;

        this->first = NULL;
        this->last = NULL;
    }
    else
    {
        temp = this->first;

        this->first = this->first->next;

        delete temp;

        this->last->next = this->first;
    }

    this->iCount--;
}

template <class T>
void SinglyCL<T>::DeleteLast()
{
    struct Snode<T> *temp = NULL;

    if(this->first == NULL && this->last == NULL)
    {
        return;
    }
    else if(this->first == this->last)
    {
        delete this->last;

        this->first = NULL;
        this->last = NULL;
    }
    else
    {
        temp = this->first;

        while(temp->next != this->last)
        {
            temp = temp->next;
        }

        delete this->last;

        this->last = temp;

        this->last->next = this->first;
    }

    this->iCount--;
}

template <class T>
void SinglyCL<T>::Display()
{
    if(this->first == NULL)
    {
        return;
    }

    struct Snode<T> *temp = this->first;

    do
    {
        cout<<"| "<<temp->data<<" | -> ";

        temp = temp->next;

    }while(temp != this->first);

    cout<<"(Back to First)\n";
}

template <class T>
int SinglyCL<T>::Count()
{
    return this->iCount;
}

template <class T>
void SinglyCL<T>::DeleteAtPos(int pos)
{
    struct Snode<T> *temp = NULL;
    struct Snode<T> *target = NULL;

    int i = 0;

    if(pos < 1 || pos > this->iCount)
    {
        cout<<"Invalid position\n";
        return;
    }

    if(pos == 1)
    {
        this->DeleteFirst();
    }
    else if(pos == this->iCount)
    {
        this->DeleteLast();
    }
    else
    {
        temp = this->first;

        for(i = 1; i < pos-1; i++)
        {
            temp = temp->next;
        }

        target = temp->next;

        temp->next = target->next;

        delete target;

        this->iCount--;
    }
}

template <class T>
void SinglyCL<T>::InsertAtPos(T no, int pos)
{
    struct Snode<T> *temp = NULL;
    struct Snode<T> *newn = NULL;

    int i = 0;

    if(pos < 1 || pos > this->iCount+1)
    {
        cout<<"Invalid position\n";
        return;
    }

    if(pos == 1)
    {
        this->InsertFirst(no);
    }
    else if(pos == this->iCount+1)
    {
        this->InsertLast(no);
    }
    else
    {
        newn = new Snode<T>;

        newn->data = no;
        newn->next = NULL;

        temp = this->first;

        for(i = 1; i < pos-1; i++)
        {
            temp = temp->next;
        }

        newn->next = temp->next;
        temp->next = newn;

        this->iCount++;
    }
}

template <class T>
class DoublyLLL
{
    private:    
        struct Dnode<T> * first;
        struct Dnode<T> * last;
        int iCount;

    public:
        DoublyLLL();
        void InsertFirst(T no);
        void InsertLast(T no);
        void DeleteFirst();
        void DeleteLast();
        void Display();
        int Count();
        void DeleteAtPos(int pos);
        void InsertAtPos(T no, int pos);
};

template <class T>
DoublyLLL<T>::DoublyLLL()
{
    cout<<"Inside constructor of DoublyLLL\n";

    this->first = NULL;
    this->last = NULL;
    this->iCount = 0;
}

template <class T>
void DoublyLLL<T>::InsertFirst(T no)
{
    struct Dnode<T> * newn = NULL;

    newn = new struct Dnode<T>;

    newn->data = no;
    newn->next = NULL;
    newn->prev = NULL;

    if(first == NULL && last == NULL)
    {
        first = newn;
        last = newn;

        
    }
    else
    {
        newn->next = first;
        first->prev = newn;

        first = newn;
    }

    iCount++;
}

template <class T>
void DoublyLLL<T>::InsertLast(T no)
{
    struct Dnode<T> * newn = NULL;

    newn = new struct Dnode<T>;

    newn->data = no;
    newn->next = NULL;
    newn->prev = NULL;

    if(first == NULL && last == NULL)
    {
        first = newn;
        last = newn;
    }
    else
    {
        last->next = newn;
        newn->prev = last;
        last = newn;
    }

    iCount++;
}

template <class T>
void DoublyLLL<T>::DeleteFirst()
{
    if(first == NULL && last == NULL)
    {
        return;
    }
    else if(first == last)
    {
        delete first;

        first = NULL;
        last = NULL;
    }
    else
    {
        first = first -> next;
        delete first->prev;

        first->prev = NULL;
    }
    iCount--;
}

template <class T>
void DoublyLLL<T>::DeleteLast()
{
    struct Dnode<T> * temp = NULL;

    if(first == NULL && last == NULL)
    {
        return;
    }
    else if(first == last)
    {
        delete first;

        first = NULL;
        last = NULL;
    }
    else
    {
        temp = first;

        while(temp -> next != last)
        {
            temp = temp -> next;
        }

        delete last;
        last = temp;

        last->next = NULL;
    }
    iCount--;
}

template <class T>
void DoublyLLL<T>::Display()
{
    if(first == NULL && last == NULL)
    {
        return;
    }

    struct Dnode<T> * temp = first;

    cout<<"NULL <=> ";

    while (temp != NULL)
    {
        cout<<"| "<<temp->data<<" | <=> ";
        temp = temp -> next;
    }
    
    cout<<"NULL\n";
}

template <class T>
int DoublyLLL<T>::Count()
{
    return iCount;
}

template <class T>
void DoublyLLL<T>::DeleteAtPos(int pos)
{
    struct Dnode<T> * temp = NULL;
    struct Dnode<T> * target = NULL;
    
    int i = 0;
    
    if(pos < 1 || pos > iCount)
    {
        cout<<"Invalid position\n";
        return;
    }

    if(pos == 1)
    {
        DeleteFirst();
    }
    else if(pos == iCount)
    {
        DeleteLast();
    }
    else
    {
        temp = first;

        for(i = 1; i < pos-1; i++)
        {
            temp = temp -> next;
        }

        target = temp -> next;

        temp->next = target->next;
        temp->next->prev = temp;

        delete target;

        iCount--;
    }
}

template <class T>
void DoublyLLL<T>::InsertAtPos(T no, int pos)
{
    struct Dnode<T> * temp = NULL;
    struct Dnode<T> * newn = NULL;

    int i = 0;

    if(pos < 1 || pos > iCount+1)
    {
        cout<<"Invalid position\n";
        return;
    }

    if(pos == 1)
    {
        InsertFirst(no);
    }
    else if(pos == iCount+1)
    {
        InsertLast(no);
    }
    else
    {
        newn = new struct Dnode<T>;

        newn->data = no;
        newn->next = NULL;
        newn->prev = NULL;

        temp = first;

        for(i = 1; i < pos -1; i++)
        {
            temp = temp -> next;
        }

        newn->next = temp -> next;
        temp->next->prev = newn;

        temp->next = newn;
        newn->prev = temp;

        iCount++;
    }
}

template <class T>
class DoublyCL
{
    private:
        struct Dnode<T> *first;
        struct Dnode<T> *last;
        int iCount;

    public:
        DoublyCL();

        void InsertFirst(T no);
        void InsertLast(T no);
        void DeleteFirst();
        void DeleteLast();
        void Display();
        int Count();
        void InsertAtPos(T no, int pos);
        void DeleteAtPos(int pos);
};

template <class T>
DoublyCL<T>::DoublyCL()
{
    cout<<"Inside constructor of DoublyCL\n";

    this->first = NULL;
    this->last = NULL;
    this->iCount = 0;
}

template <class T>
void DoublyCL<T>::InsertFirst(T no)
{
    struct Dnode<T> *newn = NULL;

    newn = new Dnode<T>;

    newn->data = no;
    newn->next = NULL;
    newn->prev = NULL;

    if(this->first == NULL)
    {
        this->first = newn;
        this->last = newn;
    }
    else
    {
        newn->next = this->first;
        this->first->prev = newn;
        this->first = newn;
    }

    this->first->prev = this->last;
    this->last->next = this->first;

    this->iCount++;
}

template <class T>
void DoublyCL<T>::InsertLast(T no)
{
    struct Dnode<T> *newn = NULL;

    newn = new Dnode<T>;

    newn->data = no;
    newn->next = NULL;
    newn->prev = NULL;

    if(this->first == NULL)
    {
        this->first = newn;
        this->last = newn;
    }
    else
    {
        newn->prev = this->last;
        this->last->next = newn;
        this->last = newn;
    }

    this->last->next = this->first;
    this->first->prev = this->last;

    this->iCount++;
}

template <class T>
void DoublyCL<T>::DeleteFirst()
{
    if(this->first == NULL)
    {
        return;
    }

    if(this->first == this->last)
    {
        delete this->first;

        this->first = NULL;
        this->last = NULL;
    }
    else
    {
        struct Dnode<T> *temp = this->first;

        this->first = this->first->next;

        this->first->prev = this->last;
        this->last->next = this->first;

        delete temp;
    }

    this->iCount--;
}

template <class T>
void DoublyCL<T>::DeleteLast()
{
    if(this->first == NULL)
    {
        return;
    }

    if(this->first == this->last)
    {
        delete this->last;

        this->first = NULL;
        this->last = NULL;
    }
    else
    {
        struct Dnode<T> *temp = this->last;

        this->last = this->last->prev;

        this->last->next = this->first;
        this->first->prev = this->last;

        delete temp;
    }

    this->iCount--;
}

template <class T>
void DoublyCL<T>::Display()
{
    if(this->first == NULL)
    {
        return;
    }

    struct Dnode<T> *temp = this->first;

    cout<<"NULL <=> ";

    do
    {
        cout<<"| "<<temp->data<<" | <=> ";

        temp = temp->next;

    }while(temp != this->first);

    cout<<"(Back to First)\n";
}

template <class T>
int DoublyCL<T>::Count()
{
    return this->iCount;
}

template <class T>
void DoublyCL<T>::InsertAtPos(T no, int pos)
{
    struct Dnode<T> *newn = NULL;
    struct Dnode<T> *temp = NULL;

    int i = 0;

    if(pos < 1 || pos > this->iCount + 1)
    {
        cout<<"Invalid position.\n";
        return;
    }

    if(pos == 1)
    {
        this->InsertFirst(no);
    }
    else if(pos == this->iCount + 1)
    {
        this->InsertLast(no);
    }
    else
    {
        newn = new Dnode<T>;

        newn->data = no;
        newn->next = NULL;
        newn->prev = NULL;

        temp = this->first;

        for(i = 1; i < pos - 1; i++)
        {
            temp = temp->next;
        }

        newn->next = temp->next;
        newn->prev = temp;

        temp->next->prev = newn;
        temp->next = newn;

        this->iCount++;
    }
}

template <class T>
void DoublyCL<T>::DeleteAtPos(int pos)
{
    struct Dnode<T> *temp = NULL;

    int i = 0;

    if(this->first == NULL)
    {
        return;
    }

    if(pos < 1 || pos > this->iCount)
    {
        cout<<"Invalid position.\n";
        return;
    }

    if(pos == 1)
    {
        this->DeleteFirst();
    }
    else if(pos == this->iCount)
    {
        this->DeleteLast();
    }
    else
    {
        temp = this->first;

        for(i = 1; i < pos; i++)
        {
            temp = temp->next;
        }

        temp->prev->next = temp->next;
        temp->next->prev = temp->prev;

        delete temp;

        this->iCount--;
    }
}

template <class T>
class Stack
{
    public:
        Snode<T> *first;
        int iCount;

        Stack();
        void push(T iNo);
        T pop();
        void Display();
        int Count();
};

template <class T>
Stack<T> :: Stack()
{
    cout<<"Stack Objects gets Created Successfully\n";

    first = NULL;
    iCount = 0;
}

template <class T>
// InsertFirst
void Stack<T> :: push(T iNo)
{
    Snode<T> *newn = NULL;

    newn = new Snode<T>;

    newn->data = iNo;
    newn->next = NULL;

    newn->next = first;
    first = newn;

    iCount++;
}

template <class T>
// DeleteFirst
T Stack<T> :: pop()
{
    T iRet = T();
    Snode<T> *temp = NULL;

    if(first == NULL)
    {
        cout<<"Stack is Empty\n";
        return T();
    }
    else
    {
        iRet = first->data;

        temp = first;
        first = first->next;
        delete(temp);

        iCount--;

        return iRet;
    }
}

template <class T>
void Stack<T> :: Display()
{
    Snode<T> *temp = NULL;

    temp = first;

    while(temp != NULL)
    {
        cout<<temp->data<<"\n";
        temp = temp->next;
    }

    cout<<endl;
}

template <class T>
int Stack<T> :: Count()
{
    return iCount;
}

template <class T>
class Queue
{
    public:
        Snode<T> *first;
        int iCount;

        Queue();
        void enqueue(T No);
        T dequeue();
        void Display();
        int Count();
};

template <class T>
Queue<T> :: Queue()
{
    cout<<"Queue object gets created successfully\n";

    first = NULL;
    iCount = 0;
}

// InsertLast
template <class T>
void Queue<T> :: enqueue(T No)
{
    Snode<T> *newn = NULL;
    Snode<T> *temp = NULL;

    newn = new Snode<T>;

    newn->data = No;
    newn->next = NULL;

    if(first == NULL)
    {
        first = newn;
    }
    else
    {
        temp = first;

        while(temp->next != NULL)
        {
            temp = temp->next;
        }

        temp->next = newn;
    }

    iCount++;
}

// DeleteFirst
template <class T>
T Queue<T> :: dequeue()
{
    T iRet = T();
    Snode<T> *temp = NULL;

    if(first == NULL)
    {
        cout<<"Queue is empty\n";
        return T();
    }
    else
    {
        iRet = first->data;

        temp = first;
        first = first->next;
        delete temp;

        iCount--;

        return iRet;
    }
}

template <class T>
void Queue<T> :: Display()
{
    Snode<T> *temp = NULL;

    temp = first;

    while(temp != NULL)
    {
        cout<<temp->data<<"\n";
        temp = temp->next;
    }

    cout<<endl;
}

template <class T>
int Queue<T> :: Count()
{
    return iCount;
}

int main()
{
    

    return 0;
}



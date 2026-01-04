#include"input.h"
#include <iostream>
using namespace std;


inputnode::inputnode(arrow dir)
{
    direction=dir;
    next=nullptr;
    prev=nullptr;

}
inputqueue::inputqueue()
{
    head=nullptr;
    tail=nullptr;

}

void inputqueue::enqueue(arrow dir)
{
    if (size<=capacity)
    {
        if(validdirection(dir))
        {
        inputnode* temp= new inputnode(dir); 
        if (size==0)
        {
            
            head=tail=temp;
            size++;
            return;
        }
        if (size==1)
        {
        
        tail=temp;
        head->next=temp;
        temp->prev=head;
        tail=temp;
        size++;
        return;
        }
        
        temp->prev=tail;
        tail->next=temp;
        tail=temp;
        size++;
        return;
        }


    }

}
bool inputqueue::validdirection(arrow newdirection)
{
    
    if (size==0)
    {
        if(currentdirection!=newdirection)
        {
            if(currentdirection==RIGHT && newdirection==LEFT)
            {return false;}
            else if(currentdirection==LEFT && newdirection==RIGHT)
            {return false;}
            else if(currentdirection==UP && newdirection==DOWN)
            {return false;}
            else if(currentdirection==DOWN && newdirection==UP)
            {return false;}
            else return true;
            return true;
        }
        
    }
    
    else if (tail->direction!=newdirection)
    {
        if(tail->direction==RIGHT && newdirection==LEFT)
        {return false;}
        else if(tail->direction==LEFT && newdirection==RIGHT)
        {return false;}
        else if(tail->direction==UP && newdirection==DOWN)
        {return false;}
        else if(tail->direction==DOWN && newdirection==UP)
        {return false;}
        else return true;
        
    }
    
    return false;
    
}

arrow inputqueue::dequeue()
{
    
    arrow nextdirection=head->direction;
    head=head->next;
    if(size==2)
    {tail=head;}
    size--;
    currentdirection=nextdirection;
    return nextdirection; 
    
}

void inputqueue::emptyqueue()
{
    head=nullptr;
    tail=nullptr;
    size=0;
    currentdirection=RIGHT;
}
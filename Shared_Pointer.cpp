// Shared pointer implementation
#include<iostream>
using namespace std;
class count{
    public:
    int counter;
    count(){
        counter=0;
    }
};
  
class shared_ptr{

    public:
    int *cnt;
      int *ptr=NULL;
    //constructor
    shared_ptr(int data){
        ptr=new int(data);
        cnt=new int(1);
    }

    // copy constructor
    shared_ptr(const shared_ptr& other){
        ptr=other.ptr;
        cnt = other.cnt;
        if(cnt!=nullptr)
            *(cnt)+=1;
        
    }


    // copy assignment operator
    shared_ptr& operator=(const shared_ptr& other){
        if(this==&other){
            return *this;
        }
        if(cnt!=nullptr){
           *cnt-=1;
            if(*cnt==0){
                delete ptr;
                delete cnt;
                cnt=nullptr;
                ptr=nullptr;
            } 
        }
        
        ptr=other.ptr;
        cnt=other.cnt;
        if(cnt!=nullptr)
            *cnt+=1;
        return *this;
    }

    // move constructor
    shared_ptr(shared_ptr && other){
        ptr=other.ptr;
        cnt=other.cnt;
        other.ptr=NULL;
        other.cnt=NULL;
    }

    //move assignment operator
    shared_ptr& operator=(shared_ptr&& other){
        if(this==&other){
            return *this;
        }
        if(cnt!=nullptr){
            *cnt-=1;
             if(*cnt==0){
                delete ptr;
                delete cnt;
                cnt=nullptr;
                ptr=nullptr;
            }
        }
        
        this->ptr=other.ptr;
        other.ptr=NULL;
        cnt=other.cnt;
        other.cnt=NULL;

        return *this;
    }


    //destructor
    ~shared_ptr(){
        if(cnt!=nullptr){
            *cnt-=1;
            if(*cnt<=0){
                delete ptr;
                delete cnt;
                ptr=nullptr;
                cnt=nullptr;
            }
        }
    }
};

int main(){
    shared_ptr p1(1);
    shared_ptr p2(10);
    shared_ptr p3 = p1;       // tests copy constructor
    p2 = p1;                  // tests copy assignment (p2's old 10 should be freed)
    shared_ptr p4 = std::move(p1);
    cout<<p1.ptr<<endl;
    cout<<p2.ptr<<endl;
    
    return 0;
}
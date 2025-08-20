#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <cmath>
#include <vector>

using namespace std;

template <typename T> struct stck{
    T thing;
    stck *next;
};

template <typename T> class stcks{
    private:
        stck<T> *top;
    public:
        stcks() {top = nullptr;}

        bool isEmpty() {return (top == nullptr);}

        stck<T> *getTop() {return top;}

        void push(T thingy){
            stck<T> *temp = new stck<T>();
            temp->thing = thingy;
            //cout << thingy << endl;
            temp->next = nullptr;
            temp->next = top;
            top = temp;
        }

        void pop(){
            if(isEmpty()){
                return;
            }
            stck<T> *temp = top;
            top = top->next;
            delete temp;
        }

        T peek(){
            return top->thing;
        }

        void print(){
            stck<T> *cur = top;
            while(cur != nullptr){
                cout << cur->num << endl;
                cur = cur->next;
            }
        }
        
        void postfix(string eqa, ofstream &out){
            stringstream ss(eqa);
            string ops;
            //cout << eqa;
            while(ss >> ops){
                if(isdigit(ops.at(0))){
                    push(stod(ops));
                    //cout << ops << endl;
                }
                else if(!isdigit(ops.at(0))){
                    double val1 = peek();
                    pop();
                    double val2 = peek();
                    pop();
                    //cout << val2 << " " << val1 << endl;
                    switch(ops.at(0)){
                        case '+':
                        {
                            push(val2 + val1);
                            break;
                        }
                        case '-':
                        {
                            push(val2 - val1);
                            break;
                        }
                        case '*':
                        {
                            push(val2 * val1);
                            break;
                        }
                        case '/':
                        {
                            if(val1 == 0){
                                return;
                            }
                            //cout << val2/val1 << endl;
                            push(val2 / val1);
                            //cout << peek() << endl;
                            break;
                        }
                        case '^':
                        {
                            push(pow(val2, val1));
                            break;
                        }
                    }
                }
            }
            //return peek();
            double res = peek();
            out << fixed << setprecision(2) << res;
            pop();
        }

        void prefix(string eqa, ofstream &out){
            stringstream ss(eqa);
            string ops;
            vector<string> pre;
            while (ss >> ops){
                pre.push_back(ops);
            }
            string revbetter = "";
            for(int i = pre.size() - 1; i >= 0; i--){
                revbetter = revbetter + pre[i] + " ";
            }
            stringstream hmm(revbetter);
            while(hmm >> ops){
                if(isdigit(ops.at(0))){
                    push(stod(ops));
                }
                else if(!isdigit(ops.at(0))){
                    double val1 = peek();
                    pop();
                    double val2 = peek();
                    pop();
                    switch(ops.at(0)){
                        case '+':
                        {
                            push(val1 + val2);
                            break;
                        }
                        case '-':
                        {
                            push(val1 - val2);
                            break;
                        }
                        case '*':
                        {
                            push(val1 * val2);
                            break;
                        }
                        case '/':
                        {
                            if(val2 == 0){
                                return;
                            }
                            push(val1 / val2);
                            break;
                        }
                        case '^':
                        {
                            push(pow(val1, val2));
                            break;
                        }
                    }
                }
            }
            double res = peek();
            out << fixed << setprecision(2) << res;
            pop();
        }
        
        int priority(char x){
            switch(x){
            case '^': return 3;
            case '*': case '/': return 2;
            case '+': case '-': return 1;
            default: return -1;
            }
        }

        bool is_it_Operator(char cha){
            return (cha == '+' || cha == '-' || cha == '*' || cha == '/' || cha == '^');
        }
        
        string infix_post(string eqa){
            stringstream ss(eqa);
            string ops;
            string post = "";
            while(!ss.eof()){
                ss >> ops;
                if(isdigit(ops.at(0))){
                    bool alltru = true;
                    for(int i = 0; i < ops.length(); i++){
                        if(!isdigit(ops.at(i))){
                            alltru = false;
                        }
                    }
                    if(alltru){
                        int num = atoi(ops.c_str());
                        post = post + to_string(num) + " ";
                    }
                    //cout << post << endl;
                }
                else if(ops.at(0) == '('){
                    push(ops.at(0));
                }
                else if(ops.at(0) == ')'){
                    //cout << "yes" << endl;
                    while(!isEmpty() && peek() != '('){
                      post = post + peek() + " ";
                      pop();
                      //cout << post << endl;
                    }
                    if(isEmpty() && peek() != '('){
                      return "Invalid";
                    }
                    else{
                      pop();
                    }
                }
                else if(is_it_Operator(ops.at(0))){
                    while(!isEmpty() && priority(peek()) >= priority(ops.at(0))){
                      post = post + peek() + " ";
                      pop();
                    }
                    push(ops.at(0));
                }
            }
            while(top != nullptr){
                if(peek() == '('){
                    return "Invalid";
                }
                if(top->next == nullptr){
                    post = post + peek();
                    pop();
                }
                else{
                    post = post + peek() + " ";
                    pop();
                }
            }
            post += '\0';
            return post;
        }
        
};
#include <iostream>
#include <algorithm>
#include <random>
#include <limits>
#include <vector>
#include <stdexcept>
#include <memory>
#include <set>
#include <cstdint>
#ifdef _WIN32
#define API extern "C" __declspec(dllexport)
#else
#define API extern "C" __attribute__((visibility("default")))
#endif
// Each record: parent index, slot, red, height (edges), priority, key count, keys.
using Buffer = std::vector<int>;
template<class N, class F> void binary(N* root,N* nil,Buffer& out,F info){
 struct Entry {N* n;int parent,slot;};
 std::vector<Entry> todo{{root,-1,0}}; int index=0;
 while(!todo.empty()) {auto e=todo.back();todo.pop_back();if(e.n==nil)continue;
 auto n=e.n;auto meta=info(n);int id=index++;
 out.insert(out.end(),{e.parent,e.slot,meta[0],meta[1],meta[2],1,n->value});
 todo.push_back({n->right,id,1});todo.push_back({n->left,id,0});}
}
namespace avl {
#include "AVL.h"

struct Access {
    static void snapshot(AVL& t, Buffer& b) {
        binary(t.root, static_cast<AVL::Node*>(nullptr), b, [](AVL::Node* n) {
            return std::vector<int>{0, n->height, 0};
        });
    }
};
} 
namespace treap {
#include "treap.h"
struct Access {static void snapshot(Treap& t,Buffer& b){binary(t.root,(Node*)nullptr,b,[](Node* n){return std::vector<int>{0,0,n->priority};});}};
}
namespace rb {
#include "RB.h"
struct Access {static void snapshot(RB& t,Buffer& b){binary(t.root,t.nil,b,[](RB::Node* n){return std::vector<int>{n->red,0,0};});}};
}
namespace splay {
#include "splay.h"
struct Access {static void snapshot(Splay& t,Buffer& b){binary(t.root,(Splay::Node*)nullptr,b,[](Splay::Node*){return std::vector<int>{0,0,0};});}};
}
namespace bt {
#include "Btree.h"
struct Access {static void snapshot(BTree& t,Buffer& b){
 struct Entry {BTree::Node* n;int parent,slot;};std::vector<Entry> todo{{t.root,-1,0}};int index=0;
 while(!todo.empty()){auto e=todo.back();todo.pop_back();auto n=e.n;if(!n)continue;int id=index++;
 b.insert(b.end(),{e.parent,e.slot,0,0,0,(int)n->keys.size()});b.insert(b.end(),n->keys.begin(),n->keys.end());
 for(int i=(int)n->children.size()-1;i>=0;--i)todo.push_back({n->children[i],id,i});}
 }};
}
struct State {
 int mode; std::set<int> keys;
 std::unique_ptr<avl::AVL> a;std::unique_ptr<rb::RB> r;std::unique_ptr<treap::Treap> t;std::unique_ptr<bt::BTree> b;std::unique_ptr<splay::Splay> s;
 State(int m,int d):mode(m){switch(m){case 0:a=std::make_unique<avl::AVL>();break;case 1:r=std::make_unique<rb::RB>();break;case 2:t=std::make_unique<treap::Treap>();break;case 3:b=std::make_unique<bt::BTree>(d);break;case 4:s=std::make_unique<splay::Splay>();break;default:throw std::invalid_argument("mode");}}
 void insert(int k){switch(mode){case 0:a->insert(k);break;case 1:r->insert(k);break;case 2:t->insert(k);break;case 3:b->insert(k);break;case 4:s->insert(k);break;}}
 void remove(int k){switch(mode){case 0:a->remove(k);break;case 1:r->remove(k);break;case 2:t->remove(k);break;case 3:b->remove(k);break;case 4:s->remove(k);break;}}
 Buffer snapshot(){Buffer v;switch(mode){case 0:avl::Access::snapshot(*a,v);break;case 1:rb::Access::snapshot(*r,v);break;case 2:treap::Access::snapshot(*t,v);break;case 3:bt::Access::snapshot(*b,v);break;case 4:splay::Access::snapshot(*s,v);break;}return v;}
};
API int ts_abi(){return 1;}
API State* ts_create(int mode,int degree){try{return new State(mode,degree);}catch(...){return nullptr;}}
API void ts_destroy(State* s){delete s;}
API int ts_add(State* s,int k){try{if(!s)return -1;if(s->keys.count(k))return 0;s->insert(k);s->keys.insert(k);return 1;}catch(...){return -1;}}
API int ts_remove(State* s,int k){try{if(!s)return -1;if(!s->keys.count(k))return 0;s->remove(k);s->keys.erase(k);return 1;}catch(...){return -1;}}
API int ts_access(State* s,int k){try{if(!s)return -1;if(!s->keys.count(k))return 0; if(s->s)return s->s->search(k)?1:0;return 1;}catch(...){return -1;}}
API int ts_snapshot(State* s,int* dest,int capacity){try{if(!s)return -1;auto b=s->snapshot();if(dest&&capacity>=(int)b.size())std::copy(b.begin(),b.end(),dest);return (int)b.size();}catch(...){return -1;}}

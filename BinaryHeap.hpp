#pragma once

#include "HeapBase.hpp"

#include<cstddef>
#include<vector>
#include<functional>

namespace pq_lab {
template<typename T,typename C=std::less<T>>
class BinaryHeap : private HeapBase<T, 2> {
   
    public:
    struct Stats{//统计数据
        unsigned long long  comparisons=0;
        std::size_t peakSize=0;//记录堆中最多同时有多少个元素
    };
    explicit BinaryHeap(C comp=C{});
    std::size_t size() const;
    bool Top(T &x)const;
    bool push(const T& x);
    bool pop(T& x);
    bool IsEmpty()const;
    void build(const std::vector<T>& a);
    std::vector<T> snapshot() const;//返回堆数组的副本，供后续文件保存使用
    Stats stats() const;//返回统计数据

    private:
    C compare_;
    Stats stats_;
    auto makeComp();
    auto makeSwp();
    void updatePeak();
};

template<typename T,typename C>
auto BinaryHeap<T,C>::makeComp(){
    return [this](std::size_t a,std::size_t b){
        ++stats_.comparisons;
        return compare_(this->heap_[a],this->heap_[b]);
    };

}

template<typename T,typename C>
auto BinaryHeap<T,C>::makeSwp(){
    return[this](std::size_t a,std::size_t b){
        T temp=this->heap_[a];
        this->heap_[a]=this->heap_[b];
        this->heap_[b]=temp;
    };

}

template<typename T,typename C>
void BinaryHeap<T,C>::updatePeak(){
    if(size()>stats_.peakSize){
        stats_.peakSize=size();
    }
}

template<typename T,typename C>
BinaryHeap<T,C>::BinaryHeap(C comp):compare_(comp){}


template<typename T,typename C>
std::size_t BinaryHeap<T,C>::size() const{
    return this->heap_.size();
}

template<typename T,typename C>
bool BinaryHeap<T,C>::Top(T &x)const{
    if(IsEmpty()){
        return false;
    }
    x=this->heap_[0];
    return true;
}

template<typename T,typename C>
bool BinaryHeap<T,C>::push(const T& x){
    this->heap_.resize(size()+1);
    this->heap_[size()-1]=x;
    updatePeak();
    this->siftUp(size()-1,makeComp(),makeSwp());
    return true;
}

template<typename T,typename C>
bool BinaryHeap<T,C>::pop(T& x) {
    if(IsEmpty()){
        return false;
    }
    x=this->heap_[0];
    this->heap_[0]=this->heap_[size()-1];
    this->heap_.resize(size()-1);
    this->siftDown(0,makeComp(),makeSwp());
    return true;
}

template<typename T,typename C>
bool BinaryHeap<T,C>::IsEmpty()const{
    return size()==0;
}

template<typename T,typename C>
void BinaryHeap<T,C>::build(const std::vector<T>& a)
{
    this->heap_=a;
    updatePeak();
    this->buildHeap(makeComp(),makeSwp());
}
template<typename T,typename C>
std::vector<T> BinaryHeap<T,C>::snapshot() const{
    return this->heap_;
}

template<typename T,typename C>
typename BinaryHeap<T,C>::Stats BinaryHeap<T,C>::stats() const{
    return stats_;
}  
} 

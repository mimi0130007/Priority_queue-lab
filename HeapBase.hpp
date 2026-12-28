#pragma once

#include<cstddef>
#include<vector>

namespace pq_lab {

template<typename T,std::size_t D>
class HeapBase{
    static_assert(D>=2,"D mustbe at least 2");
    private:
    static std::size_t parentOf(std::size_t pos){
        return (pos-1)/D;
    }
    static std::size_t firstChildOf(std::size_t pos){
        return pos*D+1;
    }
    protected:
    std::vector<T> heap_;
    template<typename C, typename S>
    void siftUp(std::size_t pos,C comp,S swp){
        while(pos>0){
            const std::size_t parent=parentOf(pos);
            if(!comp(pos,parent)){
                break;
            }
            swp(pos,parent);
            pos=parent;
        }
    }
    template<typename C, typename S>
    void siftDown(std::size_t pos,C comp,S swp){
        const std::size_t count=heap_.size();
        if(count<2){
            return ;
        }
        const std::size_t  lastParent=parentOf(count-1);
        while(pos<=lastParent){
            const std::size_t first=firstChildOf(pos);
            std::size_t best=first;
            for(std::size_t i=1;i<D && first+i<count;++i){
                const std::size_t child=first+i;
                if(comp(child,best)){
                    best=child;
                }
            }
            if(!comp(best,pos)){
                break;
            }
            swp(pos,best);
            pos=best;
        }
    }
    
        template<typename C, typename S>
        void buildHeap(C comp,S swp){
            if(heap_.size()<2){
                return;
            }
            const std::size_t lastParent=parentOf(heap_.size()-1);
            for(std::size_t pos=lastParent+1;pos>0;--pos){
                siftDown(pos-1,comp,swp);
            }
        }
    };
}
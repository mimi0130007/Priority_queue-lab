#include"codec/HuffmanCoder.hpp"
#include"pq/BinaryHeap.hpp"

namespace huffman{
    namespace{
        constexpr std::size_t MaxSymbolCount=256;//最大符号数
        constexpr std::size_t MaxNodesCount=MaxSymbolCount*2-1;//最大节点数 最多合并255次，得到256个叶子节点和255个非叶子节点
        
        struct Node{
            std::size_t freq=0;//子树总权值（频率）
            int symbol=-1;//叶子节点存符号，非叶子节点为-1
            std::size_t order=0;//创建顺序 频率相同时用来决定用谁
            Node* parent=nullptr;//父节点
            Node* left=nullptr;//左子树
            Node* right=nullptr;//右子树
        };

        struct ByFrequency{
            bool operator()(const Node*a,const Node*b)const{
                if(a->freq==b->freq){
                    return a->order < b->order;//同权值时 创建早优先
                }
                return a->freq < b->freq;//权值小的结点优先
            }
        };

        void collectCodes(const Node*p,const std::string& prefix,std::string codes[]){//已知树，记路线->编码
            if(p->symbol >= 0){
                codes[p->symbol]=prefix.empty()? "0":prefix;
                return;
            }
            collectCodes(p->left,prefix+'0',codes);
            collectCodes(p->right,prefix+'1',codes);
        }

        bool addCode(std::vector<Node>&tree,const HuffmanCode& Code){//已知编码 建树->译码
            if(Code.code.empty()||Code.code.size()>=MaxSymbolCount)//Code是编码表的一行
            {
                return false;
            }
            Node* p=&tree[0];
            for(std::size_t i=0;i<Code.code.size();i++){
                char bit=Code.code[i];
                if(bit!='1'&& bit!='0'){
                    return false;
                }
                if(p->symbol>=0){
                    return false;
                }
                Node* next=(bit=='0')?p->left:p->right;//读取孩子地址
                if(next==nullptr){//没子树->新建
                    if(tree.size()==MaxNodesCount){
                        return false;
                    }
                    tree.push_back(Node{});
                    next=&tree.back();
                    next->parent=p;
                    if(bit=='0'){
                        p->left=next;
                    }
                    else{
                        p->right=next;
                    }
                }
                p=next;
            }
            if(p->symbol>=0||p->left!=nullptr||p->right!=nullptr){
                return false;
            }
            p->symbol=Code.symbol;
            return true;
        }

    }
    //encode
    HuffmanResult HuffmanCoder::encode(const std::string& text){
        HuffmanResult result;
        if(text.empty()){
            return result;
        }
        //统计字符频率作为权值
        std::size_t freq[MaxSymbolCount]={};
        for(unsigned char c: text){
            freq[c]++;
        }
        //tree保存节点 heap存根指针
        std::vector<Node> tree;
        tree.reserve(MaxNodesCount);
        pq_lab::BinaryHeap<Node*,ByFrequency> heap;
        for(std::size_t i=0;i<MaxSymbolCount;i++){
            if(freq[i]>0){
                Node leaf;
                leaf.freq=freq[i];
                leaf.symbol=static_cast<int>(i);
                leaf.order=tree.size();
                tree.push_back(leaf);
                heap.push(&tree.back());
            }
        }
        //取权值最小两个  合并后放回堆里
        while(heap.size()>1){
            Node *a=nullptr;
            Node *b=nullptr;
            heap.pop(a);
            heap.pop(b);

            Node innode;  //内部节点
            innode.freq=a->freq+b->freq;
            innode.symbol=-1;
            innode.order=tree.size();
            innode.left=a;
            innode.right=b;
            tree.push_back(innode);
            Node* p = &tree.back();
            a->parent = p;
            b->parent = p;
            heap.push(p);
        }
        //取树跟  沿树生成编码collectCodes
        Node *root=nullptr;
        heap.Top(root);
        std::string  codes[MaxSymbolCount];
        collectCodes(root,"",codes);
        //编写编码表
        for(std::size_t i=0;i<MaxSymbolCount;i++){
            if(freq[i]>0){
                result.codeTable.push_back({static_cast<unsigned char>(i),freq[i],codes[i]});
            }
        }
        for(unsigned char c: text){
            result.codebits+=codes[c];
        }
        return result;
    }

    //decode
    bool HuffmanCoder::decode(const HuffmanResult&result,std::string &text){
        std::vector<Node> tree;
        tree.reserve(MaxNodesCount);
        tree.push_back(Node{});
        //记录每个字符要解码多少次
        std::size_t remaining[MaxSymbolCount]={};

        for(const HuffmanCode&code :result.codeTable){
            if(code.frequency==0||remaining[code.symbol]>0||!addCode(tree,code)){
                return false;
            }
            remaining[code.symbol]=code.frequency;
        }
        //按路径走树
        const Node *root=&tree[0];
        const Node *p=root;
        std::string out;
        for(char bit:result.codebits){
            if(bit!='0'&& bit!='1'){
                return false;
            }
            p=(bit=='0')? p->left:p->right;
            if(p==nullptr){
                return false;
            }
             
            const int c=p->symbol;
            if(c>=0){
                if(remaining[c]==0){
                    return false;
                }
                remaining[c]--;
                out+=static_cast<char>(c);
                p=root;
            }
        }
        if(p!=root){
            return false;
        }
        for(std::size_t count:remaining){
            if(count!=0){
                return false;
            }
        }
        text=out;
        return true;

    }
}
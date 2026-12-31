#pragma once

#include<cstddef>
#include<string>
#include<vector>

namespace huffman{

   struct HuffmanCode{
        unsigned char symbol;//字符
        std::size_t frequency;//频率
        std::string code;//字符编码
    };

    struct HuffmanResult{
        std::vector<HuffmanCode> codeTable;//编码表 默认{}
        std::string codebits;//编码后整个的二进制字符串  默认""

    };
    class HuffmanCoder{
        public:
        static HuffmanResult encode(const std::string& text);//编码
        static  bool decode(const HuffmanResult& result,std:: string& text);//解码
    };
}
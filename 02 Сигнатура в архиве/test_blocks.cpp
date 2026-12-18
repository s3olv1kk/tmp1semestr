#include "src/search.hpp"
#include <iostream>
int main(){
    const std::string sig="TMP{VIRUS}";
    for(std::size_t n:{1,3,9,10,31,512,4096,65535,65536,65537,1048576}){
        auto r=sigscan::findAllInFile("unpacked/big/dump_large.bin",sig,n);
        if(r!=std::vector<std::size_t>{65528,2113535}) return 1;
        std::cout<<"block="<<n<<" offsets=65528 2113535 OK\n";
    }
    if(sigscan::findAll("aaaaa","aaa")!=std::vector<std::size_t>{0,1,2}) return 2;
    std::cout<<"overlapping matches 0 1 2 OK\n";
}

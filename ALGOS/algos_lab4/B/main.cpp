#include <iostream>
#include <string>

int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    
    int N;
    std::string str;
    std::cin >> N >> str;

    int len = str.size();
    int to_remove = len - N;

    std::string result;
    result.reserve(len);

    for (int i = 0; i < str.size(); i++){
        while (!result.empty() && to_remove > 0 && result.back() < str[i]){
            result.pop_back();
            to_remove--;
        }
        result.push_back(str[i]);
    }

    result.resize(N);
    std::cout << result << '\n';

    return 0;

}
#include <string>
#include <cmath>
#include <algorithm>


std::string decToAZ(int num) {
    std::string res;
    int rem;
    while (num > 0) {
        num -= 1;
        rem = num % 26;
        res += (char) (((int)'A') + rem);
        num = std::floor(num / 26);
    }
    std::reverse(res.begin(), res.end());
    return res;
}




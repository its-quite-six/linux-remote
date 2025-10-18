#include <iostream>
#include <boost/filesystem.hpp>
#include <boost/algorithm/string.hpp>
#include <vector>
#include <string>
#include "../Util.hpp"

int main()
{
    // std::vector<std::string> v;
    // std::string s("你好\3\3\3\3\3过的怎么样\3aaaa.html");
    // std::string sep = "\3";
    // boost::split(v, s, boost::is_any_of(sep), boost::token_compress_on);

    // for (auto &s : v)
    // {
    //     std::cout << s << std::endl;
    // }
    // std::cout << std::endl;
    std::string query = "filesystem";
    std::vector<std::string> v;
    ns_util::JieBaUtil::CutForSerach(query, &v);
    for (auto &e : v)
    {
        std::cout << e << std::endl;
    }

    return 0;
}
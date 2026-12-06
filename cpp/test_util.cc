#include "test_util.h"

std::vector<std::pair<size_t, std::string>> read_file(const std::string& path)
{
    std::ifstream file(path.c_str());
    CHECK(file.is_open(), "Failed to open file %s.", path.c_str())
    size_t line_number = 0;
    std::vector<std::pair<size_t, std::string>> lines;
    std::string line;
    while (std::getline(file, line))
    {
        ++line_number;
        line = line.substr(0, line.rfind('#', 0));
        if (!line.empty())
        {
            lines.emplace_back(line_number, line);
        }
    }
    file.close();

    return lines;
}

namespace
{

std::vector<char> slurp(const std::string& path)
{
    FILE* f = std::fopen(path.c_str(), "rb");
    CHECK(f != nullptr, "Failed to open file %s.", path.c_str())
    std::vector<char> buf;
    std::vector<char> chunk(size_t{1} << 20);
    size_t n = 0;
    while ((n = std::fread(chunk.data(), 1, chunk.size(), f)) > 0)
    {
        buf.insert(buf.end(), chunk.begin(), chunk.begin() + static_cast<std::ptrdiff_t>(n));
    }
    std::fclose(f);
    buf.push_back('\0');
    return buf;
}

struct Parser
{
    const char* p;
    long long next()
    {
        while (*p != '\0' && *p != '-' && (*p < '0' || *p > '9'))
        {
            ++p;
        }
        CHECK(*p != '\0', "Unexpected end of input.")
        const bool neg = *p == '-';
        if (neg)
        {
            ++p;
        }
        long long v = 0;
        while (*p >= '0' && *p <= '9')
        {
            v = v * 10 + (*p - '0');
            ++p;
        }
        return neg ? -v : v;
    }
};

}  // namespace

Instance read_instance(const std::string& path)
{
    const std::vector<char> buf = slurp(path);
    Parser in{buf.data()};
    const long long n = in.next(), m = in.next(), range = in.next();
    in.next();  // D: not used in Level 1
    in.next();  // K: not used in Level 1
    Instance inst;
    inst.range = static_cast<int>(range);
    inst.roasteries.resize(static_cast<size_t>(n));
    for (Roastery& r : inst.roasteries)
    {
        r.x = static_cast<int>(in.next());
        r.y = static_cast<int>(in.next());
    }
    inst.cafes.resize(static_cast<size_t>(m));
    for (Cafe& c : inst.cafes)
    {
        c.x = static_cast<int>(in.next());
        c.y = static_cast<int>(in.next());
        c.demand = static_cast<int>(in.next());
    }
    return inst;
}

std::vector<int> read_expected(const std::string& path)
{
    const std::vector<char> buf = slurp(path);
    Parser in{buf.data()};
    const long long m = in.next();
    std::vector<int> owner(static_cast<size_t>(m));
    for (int& o : owner)
    {
        o = static_cast<int>(in.next());
    }
    return owner;
}

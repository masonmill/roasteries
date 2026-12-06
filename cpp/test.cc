// Practice harness. Don't edit this file: write your code in solution.cc.
//
// Usage: test.out OUT_PATH TEST_CASE
//   TEST_CASE is a file in test/. Each non-comment line is one case:
//       name  input_file  answer_file
//   with paths relative to the TEST_CASE file. For each case, the harness loads the input
//   (not timed), calls assign() RUNS times (default 3; set the RUNS environment variable to
//   change it), keeps the best time, and checks the result against the answer file.
//   One line per passing case, "name best_ms", is appended to OUT_PATH for test.sh.

#include "test_util.h"

namespace
{

std::string dir_of(const std::string& path)
{
    const size_t slash = path.rfind('/');
    return slash == std::string::npos ? std::string(".") : path.substr(0, slash);
}

int runs_from_env()
{
    const char* s = std::getenv("RUNS");
    if (s == nullptr)
    {
        return 3;
    }
    const int runs = std::atoi(s);
    return runs < 1 ? 1 : runs;
}

}  // namespace

int main(int argc, char** argv)
{
    CHECK(argc == 3, "Usage: %s OUT_PATH TEST_CASE", argv[0])
    const std::string out_path = argv[1];
    const std::string test_path = argv[2];
    const std::string dir = dir_of(test_path);
    const int runs = runs_from_env();

    for (const auto& entry : read_file(test_path))
    {
        const size_t line_number = entry.first;
        std::istringstream fields(entry.second);
        std::string name, input_file, answer_file;
        fields >> name >> input_file >> answer_file;
        CHECK(!answer_file.empty(), "%s:%zu: expected 'name input_file answer_file'.",
              test_path.c_str(), line_number)

        printf(BOLD "%-12s" RESET, name.c_str());
        fflush(stdout);

        const Instance inst = read_instance(dir + "/" + input_file);
        const std::vector<int> expected = read_expected(dir + "/" + answer_file);
        CHECK(expected.size() == inst.cafes.size(), "Answer file %s doesn't match input %s.",
              answer_file.c_str(), input_file.c_str())
        printf(GRAY " N=%-6zu M=%-8zu" RESET, inst.roasteries.size(), inst.cafes.size());
        fflush(stdout);

        double best_ms = 0.0;
        std::vector<int> got;
        for (int run = 0; run < runs; ++run)
        {
            const auto start = std::chrono::steady_clock::now();
            got = assign(inst.roasteries, inst.cafes, inst.range);
            const auto stop = std::chrono::steady_clock::now();
            const double ms = std::chrono::duration<double, std::milli>(stop - start).count();
            if (run == 0 || ms < best_ms)
            {
                best_ms = ms;
            }

            if (got.size() != expected.size())
            {
                printf("\n");
                FAIL("%s: returned %zu entries, expected one per cafe (%zu).", name.c_str(),
                     got.size(), expected.size())
            }
            for (size_t c = 0; c < expected.size(); ++c)
            {
                if (got[c] != expected[c])
                {
                    printf("\n");
                    FAIL("%s: cafe %zu at (%d, %d): got %d, expected %d.", name.c_str(), c,
                         inst.cafes[c].x, inst.cafes[c].y, got[c], expected[c])
                }
            }
        }

        printf(GREEN " PASS" RESET "  best of %d: " CYAN "%10.3f ms" RESET "\n", runs, best_ms);
        fflush(stdout);

        FILE* out = std::fopen(out_path.c_str(), "a");
        CHECK(out != nullptr, "Failed to open %s.", out_path.c_str())
        std::fprintf(out, "%s %.3f\n", name.c_str(), best_ms);
        std::fclose(out);
    }
    return 0;
}

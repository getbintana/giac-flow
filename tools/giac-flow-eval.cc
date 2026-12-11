// giac-flow-eval -- evaluate each argument (or each stdin line) with Giac and
// print the answer, one line each, with the time it took.
//
// SPDX-License-Identifier: GPL-3.0-or-later
#include "giac.h"

#include <chrono>
#include <iostream>
#include <string>

using namespace giac;

static void run(const std::string &line, context *ct)
{
    auto start = std::chrono::steady_clock::now();
    std::string answer;
    try {
        gen g(line, ct);
        answer = eval(g, 1, ct).print(ct);
    } catch (std::runtime_error &error) {
        answer = std::string("ERROR: ") + error.what();
    }
    double ms = std::chrono::duration<double, std::milli>(
                    std::chrono::steady_clock::now() - start).count();
    std::cout << line << " -> " << answer << "  (" << ms << " ms)" << std::endl;
}

int main(int argc, char *argv[])
{
    context ct;
    if (argc > 1) {
        for (int i = 1; i < argc; i++)
            run(argv[i], &ct);
        return 0;
    }
    std::string line;
    while (std::getline(std::cin, line))
        if (!line.empty())
            run(line, &ct);
    return 0;
}

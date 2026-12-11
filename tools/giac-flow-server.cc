// giac-flow-server -- the library in a process of its own: one JSON request
// per line on stdin, one JSON answer per line on stdout, in order.
//
//   giac-flow-server ['{"digits":12,"timeout_ms":20000}']
//
// The requests and answers are gf_call's (include/giac-flow.h).  A caller
// that needs a hard deadline, or must survive a crash in Giac, runs this and
// kills it when it does not answer in time.
//
// SPDX-License-Identifier: GPL-3.0-or-later
#include "giac-flow.h"

#include <cstdio>
#include <iostream>
#include <string>

int main(int argc, char *argv[])
{
    gf_session *session = gf_open(argc > 1 ? argv[1] : nullptr);
    if (!session) {
        std::fprintf(stderr, "giac-flow-server: the options are not a JSON object\n");
        return 2;
    }
    std::ios::sync_with_stdio(false);
    std::string line;
    while (std::getline(std::cin, line)) {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (line.empty())
            continue;
        char *answer = gf_call(session, line.c_str());
        std::fputs(answer, stdout);
        std::fputc('\n', stdout);
        std::fflush(stdout);
        gf_free(answer);
    }
    gf_close(session);
    return 0;
}

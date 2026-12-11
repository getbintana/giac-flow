// giac-steps -- the step engine on the command line, in the output format of
// FlowCE's host driver (tools/hostgiac/driver.cc, -S), so the step corpus of
// bintana-giac-flow runs against it unchanged:
//
//   giac-steps -S -e "integrate(x*sin(x),x)" [-e ...]
//
//   == integrate(x*sin(x),x)   [ok, 2 steps, 3 ms]
//     Integration by parts:  integrate(x*sin(x),x)=...
//     = ...
//
// FlowCE's driver first runs the calculator's input pre-pass (TI notation:
// 2sinx, log as log10); this one reads Giac syntax as it is.  STEPS_ALARM_MS
// (20000 by default) is the budget, after which Giac's interruption flags are
// raised.  STEPS_METHOD picks a problem's other method, as in FlowCE.
//
// SPDX-License-Identifier: GPL-3.0-or-later
#include "steps.h"

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

using namespace giac;

extern giac::context *contextptr; // the library's (answer.cc reads it)

namespace {

// Raises Giac's flags after the budget unless the call ends first.
class Alarm {
public:
    explicit Alarm(long ms) : done_(false)
    {
        if (ms <= 0)
            return;
        thread_ = std::thread([this, ms] {
            std::unique_lock<std::mutex> lock(mutex_);
            if (!ended_.wait_for(lock, std::chrono::milliseconds(ms),
                                 [this] { return done_; }))
                ctrl_c = interrupted = true;
        });
    }
    ~Alarm()
    {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            done_ = true;
        }
        ended_.notify_one();
        if (thread_.joinable())
            thread_.join();
        ctrl_c = kbd_interrupted = interrupted = false;
    }

private:
    bool done_;
    std::mutex mutex_;
    std::condition_variable ended_;
    std::thread thread_;
};

void print_steps(const char *s)
{
    const char *alarm = getenv("STEPS_ALARM_MS");
    std::vector<step_t> v;
    bool ok = false;
    std::string error;
    auto t0 = std::chrono::steady_clock::now();
    {
        Alarm a(alarm ? atol(alarm) : 20000);
        steps_method = getenv("STEPS_METHOD") ? atoi(getenv("STEPS_METHOD")) : 0;
        try {
            gen g(s, contextptr);
            // a textbook factorization is over the rationals, as on the
            // calculator, whose Giac cannot factor with square roots:
            // x^10-1 into (x-1)(x+1) and two quartics, not quadratics over
            // Q(sqrt(5)).  Integrals and equations keep the roots.
            const bool factoring = g.is_symb_of_sommet(at_factor);
            const bool roots = withsqrt(contextptr);
            if (factoring)
                withsqrt(false, contextptr);
            ok = steps_of(g, v, contextptr);
            withsqrt(roots, contextptr);
        } catch (std::runtime_error &e) {
            error = e.what();
            ok = false;
        }
    }
    double ms = std::chrono::duration<double, std::milli>(
                    std::chrono::steady_clock::now() - t0).count();
    printf("== %s   [%s, %d steps, %.0f ms]\n", s, ok ? "ok" : "NO STEPS",
           (int)v.size(), ms);
    if (!error.empty())
        printf("   error: %s\n", error.c_str());
    if (steps_methods > 1)
        printf("   method %d of %d: %s\n", steps_method % steps_methods + 1,
               steps_methods, steps_method_name);
    for (unsigned i = 0; (ok || getenv("STEPS_REJECTED")) && i < v.size(); ++i) {
        const char *t = steps_title(v[i]);
        std::string math;
        try {
            math = steps_math(v[i], contextptr).print(contextptr);
        } catch (std::runtime_error &e) {
            math = std::string("<") + e.what() + ">";
        }
        printf("%s%*s%s%s%s\n", ok ? "" : "x", 2 + 4 * v[i].depth - !ok, "",
               *t ? t : "", *t ? ":  " : "= ", math.c_str());
    }
    std::string answer;
    try {
        gen g(s, contextptr);
        answer = eval(g, 1, contextptr).print(contextptr);
    } catch (std::runtime_error &e) {
        answer = std::string("error: ") + e.what();
    }
    printf("   FlowCE answer: %s\n", answer.c_str());
    fflush(stdout);
}

} // namespace

int main(int argc, char *argv[])
{
    contextptr = new context;
    bool steps = false;
    std::vector<const char *> inputs;
    for (int i = 1; i < argc; ++i) {
        if (!strcmp(argv[i], "-S"))
            steps = true;
        else if (!strcmp(argv[i], "-e") && i + 1 < argc)
            inputs.push_back(argv[++i]);
    }
    if (!steps) {
        fprintf(stderr, "usage: giac-steps -S -e EXPR [-e EXPR ...]\n");
        return 2;
    }
    for (const char *s : inputs)
        print_steps(s);
    return 0;
}

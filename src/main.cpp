#include <windows.h>
#include "blook/blook.h"

int main(int argc, char** argv) {
    auto process = blook::Process::self();
    auto hook = process->module("user32.dll").value()
                       ->exports("MessageBoxA")
                       ->inline_hook();
    hook->install([=](int64_t a, char *text, char *title, int64_t b) {
        // DRY: All types are only written once!
        return hook->call_trampoline<int64_t>(a, "oh yes", text, b);
    });

    MessageBoxA(nullptr, "hi", "hi", 0);
}

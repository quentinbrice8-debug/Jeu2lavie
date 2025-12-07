#ifdef _WIN32
#include <windows.h>

extern int main();

// Simple WinMain wrapper that forwards to `main()` so the linker
// finds an entry point when a WinMain symbol is expected.
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd) {
    (void)hInstance; (void)hPrevInstance; (void)lpCmdLine; (void)nShowCmd;
    return main();
}
#endif

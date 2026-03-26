#include <iostream>
#include <cmath>
#include <cstring>
#include <thread>
#include <chrono>

#ifdef _WIN32
#include <windows.h>
#endif

// Definicje kolorów ANSI dla terminala
#define ANSI_COLOR_PINK    "\x1b[38;5;206m"
#define ANSI_COLOR_DOUGH   "\x1b[38;5;172m"
#define ANSI_COLOR_RESET   "\x1b[0m"

void enableANSI() {
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
#endif
}

int main() {
    enableANSI();

    float A = 0, B = 0;
    float i, j;
    float z[1760];
    char b[1760];
    const char* colorBuffer[1760]; // Bufor przechowujący kolory dla każdego znaku

    std::cout << "\x1b[2J"; 

    while (true) {
        std::memset(b, 32, 1760);
        std::memset(z, 0, 1760 * sizeof(float));
        
        // Domyślny kolor to reset
        for(int c=0; c<1760; c++) colorBuffer[c] = ANSI_COLOR_RESET;

        for (j = 0; j < 6.28; j += 0.07) {
            for (i = 0; i < 6.28; i += 0.02) {
                float c = std::sin(i);
                float d = std::cos(j);
                float e = std::sin(A);
                float f = std::sin(j);
                float g = std::cos(A);
                float h = d + 2;
                float D = 1 / (c * h * e + f * g + 5);
                float l = std::cos(i);
                float m = std::cos(B);
                float n = std::sin(B);
                float t = c * h * g - f * e;
                
                int x = 40 + 30 * D * (l * h * m - t * n);
                int y = 12 + 15 * D * (l * h * n + t * m);
                int o = x + 80 * y;
                
                // Jasność
                int N = 8 * ((f * e - c * d * g) * m - c * d * e - f * g - l * d * n);
                
                if (22 > y && y > 0 && x > 0 && 80 > x && D > z[o]) {
                    z[o] = D;
                    b[o] = ".,-~:;=!*#$@"[N > 0 ? N : 0];

                    // --- NOWA LOGIKA KOLORÓW ---
                    // Używamy promienia 'i' (obrót wokół przekroju torusa)
                    // aby określić, czy jesteśmy na górze (lukier) czy dole (ciasto).
                    // i=0 to "wnętrze/dół", i=PI/2 to "góra", i=PI to "zewnątrz/dół"

                    if (i > 0.5 && i < 2.5) { // Jesteśmy na "górze"
                        colorBuffer[o] = ANSI_COLOR_PINK;
                        // Opcjonalnie: jaśniejsze znaki dla lukru (połysk)
                        b[o] = ".-=+#$@"[N > 0 ? (N/2)+1 : 0]; // Prostsza paleta, mocniejszy efekt
                    } else { // Jesteśmy na "dole" lub w "środku"
                        colorBuffer[o] = ANSI_COLOR_DOUGH;
                    }
                }
            }
        }
        
        std::cout << "\x1b[H";
        for (int k = 0; k < 1760; k++) {
            // Wypisujemy kolor, potem znak
            std::cout << colorBuffer[k] << (k % 80 ? b[k] : '\n');
        }
        
        A += 0.04;
        B += 0.02;
        
        std::this_thread::sleep_for(std::chrono::milliseconds(30));
    }
    return 0;
}
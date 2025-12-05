

#include <iostream>
#include <fstream>
#include <complex>
#include <vector>

// Настройки изображения
const int WIDTH = 800;
const int HEIGHT = 600;
const int MAX_ITER = 100;

// Структура цвета RGB
struct Color {
    int r, g, b;
};

// Функция для вычисления цвета пикселя на основе количества итераций
Color getColor(int iterations) {
    if (iterations == MAX_ITER) return {0, 0, 0};

    // Простая палитра
    int r = (iterations * 9) % 256;
    int g = (iterations * 2) % 256;
    int b = (iterations * 5) % 256;
    return {r, g, b};
}

int main() {
    std::vector<Color> image(WIDTH * HEIGHT);

    std::cout << "Rendering Mandelbrot Fractal..." << std::endl;

    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            // Масштабирование координат к диапазону Мандельброта
            // x: [-2.5, 1.0], y: [-1.0, 1.0]
            double real = (x - WIDTH / 1.3) * 2.7 / WIDTH;
            double imag = (y - HEIGHT / 2.0) * 2.4 / HEIGHT;
            
            std::complex<double> c(real, imag);
            std::complex<double> z = 0;
            int iter = 0;

            while (std::abs(z) <= 2.0 && iter < MAX_ITER) {
                z = z * z + c;
                iter++;
            }

            image[y * WIDTH + x] = getColor(iter);
        }
    }

    // Сохранение в формат PPM (Portable Pixel Map)
    // Этот формат открывается большинством просмотрщиков (GIMP, Photoshop, IrfanView)
    std::ofstream file("mandelbrot.ppm");
    if (file.is_open()) {
        file << "P3\n" << WIDTH << " " << HEIGHT << "\n255\n";
        for (const auto& pixel : image) {
            file << pixel.r << " " << pixel.g << " " << pixel.b << "\n";
        }
        file.close();
        std::cout << "Image saved to mandelbrot.ppm" << std::endl;
    } else {
        std::cerr << "Unable to write file!" << std::endl;
        return 1;
    }

    return 0;
}

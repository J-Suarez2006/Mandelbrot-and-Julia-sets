#include <iostream>
#include <cmath>
#include "writebmp.hpp"

class Complex
{
    public:
    Complex(float a, float b) 
    : real(a), imaginary(b) {}

    inline float a() const {return real;}
    inline float b() const {return imaginary;}

    inline float magnitude2() const {return real * real + imaginary * imaginary;}
    inline float magnitude() const {return std::sqrt(magnitude2());}

    inline Complex operator-() const
    {
        return Complex(-a(), -b());
    }

    private:
    float real;
    float imaginary;
};

inline std::ostream& operator<<(std::ostream& os, const Complex& c)
{
    os << c.a() << " + " << c.b() << "i";
    return os;
}

inline Complex operator*(const Complex& c1, const Complex& c2) 
{
    return Complex(
        c1.a() * c2.a() - c1.b() * c2.b(),
        c1.a() * c2.b() + c2.a() * c1.b()
    );
}

inline Complex operator+(const Complex& c1, const Complex& c2)
{
    return Complex(
        c1.a() + c2.a(),
        c1.b() + c2.b()
    );
}

inline Complex operator-(const Complex& c1, const Complex& c2)
{
    return c1 + (-c2);
}

struct EscapeData
{
    bool escaped;
    int iterations;
};

EscapeData mandelbrot(const Complex& c)
{
    constexpr int MAX_ITER {1000};
    constexpr float ESCAPE_RADIUS {4.0f};

    Complex z(.87, .2);
    EscapeData res{false, 1000};
    for (int i = 0; i < MAX_ITER; ++i)
    {
        if (z.magnitude2() > ESCAPE_RADIUS)
        {
            res.escaped = true;
            res.iterations = i;
            break;
        }

        z = z * z + c;
    }

    return res;
}

EscapeData julia(Complex z)
{
    constexpr int MAX_ITER {1000};
    constexpr float ESCAPE_RADIUS {4.0f};

    Complex c(-.8, .156);
    EscapeData res{false, 1000};
    for (int i = 0; i < MAX_ITER; ++i)
    {
        if (z.magnitude2() > ESCAPE_RADIUS)
        {
            res.escaped = true;
            res.iterations = i;
            break;
        }

        z = z * z + c;
    }

    return res;
}

EscapeData burningShip(Complex c)
{
    constexpr int MAX_ITER {1000};
    constexpr float ESCAPE_RADIUS {4.0f};

    Complex z(0, 0);
    EscapeData res{false, 1000};
    for (int i = 0; i < MAX_ITER; ++i)
    {
        if (z.magnitude2() > ESCAPE_RADIUS)
        {
            res.escaped = true;
            res.iterations = i;
            break;
        }

        Complex temp(std::abs(z.a()), std::abs(z.b()));
        z = temp * temp + c;
    }

    return res;
}

int main()
{

    int image_width = 1020;
    int image_height = 680;

    writeBMP::pixel_array image (image_height, std::vector<PIXEL_COLOR>(image_width, PIXEL_COLOR{}));
    PIXEL_COLOR blue = {0x00, 0x00, 0xFF};

    for (int i = 0; i < image_height; ++i)
    {
        std::cout << "scanlines remaining: " << image_height - i << std::endl;
        for (int j = 0; j < image_width; ++j)
        {
            float real = (float(j) / image_width) * 3.5f - 2.5f;
            float imaginary = (image_height - i) / float(image_height) * 2.0f - 1;

            EscapeData data = burningShip(Complex(real, imaginary));
            if (data.escaped) 
            {
                float factor = std::sqrt(float(data.iterations) / 1000);

                image[i][j] = {
                    0x00,
                    0x00,
                    static_cast<uint8_t>(0xff * factor * 1.5)
                };
                
                continue;
            }

            float factor = std::sqrt(float(data.iterations) / 1000);
            image[i][j] = {0x00, 0x00, 0x00};
        }
        system("cls");
    }

    writeFile(image, "burning ship");

}
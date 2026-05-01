#include <iostream>
#include <cstring>
#include <iomanip>
#include <cmath>
#include <stdexcept>

class PointND
{
    short *coords{nullptr};
    size_t dims{0};

    class Proxy
    {
        PointND *point = nullptr;
        int index = -1;

    public:
        Proxy(PointND *p, int i) : point{p}, index{i} {}

        operator int() const
        {
            if (this->index < 0 || this->index > this->point->dims - 1)
            {
                return 0;
            }

            return this->point->coords[index];
        }

        short operator=(short value)
        {
            if (this->index >= 0 && this->index < this->point->dims)
            {
                this->point->coords[index] = value;
            }

            return value;
        }
    };

public:
    PointND() = default;

    PointND(short *cds, size_t len) : dims(len)
    {
        this->coords = new short[dims];
        for (size_t i = 0; i < dims; ++i)
        {
            this->coords[i] = cds[i];
        }
    }

    PointND(const PointND &other) : dims(other.dims)
    {
        this->coords = new short[other.dims];
        for (size_t i = 0; i < other.dims; ++i)
        {
            this->coords[i] = other.coords[i];
        }
    }

    ~PointND()
    {
        delete[] coords;
    }

    int get_dims() const
    {
        return this->dims;
    }

    Proxy operator[](int index)
    {
        return Proxy(this, index);
    }

    PointND &operator=(const PointND &other)
    {
        if (this != &other)
        {
            delete[] this->coords;

            this->dims = other.dims;
            this->coords = new short[dims];

            for (size_t i = 0; i < dims; ++i)
            {
                this->coords[i] = other.coords[i];
            }
        }

        return *this;
    }

    PointND &operator++()
    {
        for (size_t i = 0; i < dims; ++i)
        {
            ++this->coords[i];
        }

        return *this;
    }

    PointND operator++(int)
    {
        PointND res(this->coords, this->dims);

        for (size_t i = 0; i < dims; ++i)
        {
            this->coords[i]++;
        }

        return res;
    }

    PointND &operator--()
    {
        for (size_t i = 0; i < dims; ++i)
        {
            --this->coords[i];
        }

        return *this;
    }

    PointND operator--(int)
    {
        PointND res(this->coords, this->dims);

        for (size_t i = 0; i < dims; ++i)
        {
            this->coords[i]--;
        }

        return res;
    }

    PointND &operator+=(const PointND &other)
    {
        if (other.dims == this->dims)
        {
            for (size_t i = 0; i < this->dims; ++i)
            {
                this->coords[i] += other.coords[i];
            }
        }

        return *this;
    }

    PointND &operator-=(const PointND &other)
    {
        if (other.dims == this->dims)
        {
            for (size_t i = 0; i < this->dims; ++i)
            {
                this->coords[i] -= other.coords[i];
            }
        }

        return *this;
    }
};

class LineDouble
{
    double x0{0}, y0{0}, x1{0}, y1{0};

public:
    LineDouble(double x0 = 0.0, double y0 = 0.0, double x1 = 0.0, double y1 = 0.0) : x0(x0), y0(y0), x1(x1), y1(y1) {}

    void set_coords(double a, double b, double c, double d)
    {
        this->x0 = a;
        this->y0 = b;
        this->x1 = c;
        this->y1 = d;
    }

    void get_coords(double &a, double &b, double &c, double &d) const
    {
        a = this->x0;
        b = this->y0;
        c = this->x1;
        d = this->y1;
    }

    LineDouble operator+(const LineDouble &other) const
    {
        return LineDouble(this->x0 + other.x0, this->y0 + other.y0, this->x1 + other.x1, this->y1 + other.y1);
    }

    LineDouble &operator+=(double value)
    {
        this->x0 += value;
        this->y0 += value;
        this->x1 += value;
        this->y1 += value;

        return *this;
    }

    LineDouble &operator+=(const LineDouble &other)
    {
        this->x0 += other.x0;
        this->y0 += other.y0;
        this->x1 += other.x1;
        this->y1 += other.y1;

        return *this;
    }

    LineDouble &operator-=(double value)
    {
        this->x0 -= value;
        this->y0 -= value;
        this->x1 -= value;
        this->y1 -= value;

        return *this;
    }

    LineDouble &operator-=(const LineDouble &other)
    {
        this->x0 -= other.x0;
        this->y0 -= other.y0;
        this->x1 -= other.x1;
        this->y1 -= other.y1;

        return *this;
    }

    LineDouble operator++()
    {
        this->x0 += 0.1;
        this->y0 += 0.1;
        this->x1 += 0.1;
        this->y1 += 0.1;

        return *this;
    }

    LineDouble operator++(int)
    {
        LineDouble res(*this);

        this->x0 += 0.1;
        this->y0 += 0.1;
        this->x1 += 0.1;
        this->y1 += 0.1;

        return res;
    }

    LineDouble operator--()
    {
        this->x0 -= 0.1;
        this->y0 -= 0.1;
        this->x1 -= 0.1;
        this->y1 -= 0.1;

        return *this;
    }

    LineDouble operator--(int)
    {
        LineDouble res(*this);

        this->x0 -= 0.1;
        this->y0 -= 0.1;
        this->x1 -= 0.1;
        this->y1 -= 0.1;

        return res;
    }
};

int main(void)
{
    LineDouble ln1(1, 2, 3, 4), ln2(10, 20, 30, 40);
    LineDouble ln = ln1 + ln2;   // сложение соответствующих координат между собой (объекты ln1, ln2 не меняются)
    LineDouble r_1 = ln1 += 1.5; // к каждой координате прибавляется значение 1.5
    LineDouble r_2 = ln2 -= 0.1; // от каждой координаты вычитается значение 0.1
    LineDouble r_3 = ln2 += ln1; // сумма соответствующих координат с сохранением результата в объекте ln2
    LineDouble r_4 = ln1 -= ln2; // разность соответствующих координат с сохранением результата в объекте ln1
    ln1++;                       // увеличение каждой координаты на 0.1
    ++ln1;                       // увеличение каждой координаты на 0.1
    ln2--;                       // уменьшение каждой координаты на 0.1
    --ln2;                       // уменьшение каждой координаты на 0.1
    return 0;
}
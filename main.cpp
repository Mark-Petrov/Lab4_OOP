#include <iostream>
#include <memory>
#include <cmath>
#include <vector>

const double PI = 3.14159265358979323846;

class Point {
private:
    double x_, y_;
    
public:
    Point(double x, double y) : x_(x), y_(y) {}
    
    double getX() const { return x_; }
    double getY() const { return y_; }
    
    void print() const {
        std::cout << "(" << x_ << ", " << y_ << ")";
    }
};

class Figure {
public:
    virtual ~Figure() = default;
    
    virtual Point getCenter() const = 0;
    virtual double calculateArea() const = 0;
    virtual void printVertices() const = 0;
    
    bool operator==(const Figure& other) const {
        return calculateArea() == other.calculateArea();
    }
};

class Octagon : public Figure {
private:
    Point center_;
    double radius_;
    
public:
    Octagon(double centerX, double centerY, double radius) 
        : center_(centerX, centerY), radius_(radius) {}
    
    Point getCenter() const override {
        return center_;
    }
    
    double calculateArea() const override {
        return 2 * radius_ * radius_ * std::sin(PI / 4);
    }
    
    void printVertices() const override {
        std::cout << "Вершины восьмиугольника:\n";
        for(int i = 0; i < 8; ++i) {
            double angle = i * PI / 4;
            double x = center_.getX() + radius_ * std::cos(angle);
            double y = center_.getY() + radius_ * std::sin(angle);
            std::cout << "  ";
            Point(x, y).print();
            std::cout << "\n";
        }
    }
};

class Triangle : public Figure {
private:
    Point center_;
    double radius_;
    
public:
    Triangle(double centerX, double centerY, double radius)
        : center_(centerX, centerY), radius_(radius) {}
    
    Point getCenter() const override {
        return center_;
    }
    
    double calculateArea() const override {
        return 3 * std::sqrt(3) * radius_ * radius_ / 4;
    }
    
    void printVertices() const override {
        std::cout << "Вершины треугольника:\n";
        for(int i = 0; i < 3; ++i) {
            double angle = i * 2 * PI / 3;
            double x = center_.getX() + radius_ * std::cos(angle);
            double y = center_.getY() + radius_ * std::sin(angle);
            std::cout << "  ";
            Point(x, y).print();
            std::cout << "\n";
        }
    }
};

class Square : public Figure {
private:
    Point center_;
    double radius_;
    
public:
    Square(double centerX, double centerY, double radius)
        : center_(centerX, centerY), radius_(radius) {}
    
    Point getCenter() const override {
        return center_;
    }
    
    double calculateArea() const override {
        return 2 * radius_ * radius_;
    }
    
    void printVertices() const override {
        std::cout << "Вершины квадрата:\n";
        for(int i = 0; i < 4; ++i) {
            double angle = i * PI / 2 + PI / 4;
            double x = center_.getX() + radius_ * std::cos(angle);
            double y = center_.getY() + radius_ * std::sin(angle);
            std::cout << "  ";
            Point(x, y).print();
            std::cout << "\n";
        }
    }
};

class FigureCollection {
private:
    std::vector<std::shared_ptr<Figure>> figures_;
    
public:
    void addFigure(std::shared_ptr<Figure> figure) {
        figures_.push_back(figure);
    }
    
    void removeFigure(size_t index) {
        if(index < figures_.size()) {
            figures_.erase(figures_.begin() + index);
        }
    }
    
    std::shared_ptr<Figure> getFigure(size_t index) const {
        if(index < figures_.size()) {
            return figures_[index];
        }
        return nullptr;
    }
    
    size_t count() const {
        return figures_.size();
    }
    
    void printAll() const {
        double totalArea = 0;
        
        std::cout << "\n=== Информация о фигурах ===\n\n";
        
        for(size_t i = 0; i < figures_.size(); ++i) {
            std::cout << "Фигура #" << (i + 1) << ":\n";
            figures_[i]->printVertices();
            
            std::cout << "Центр: ";
            figures_[i]->getCenter().print();
            std::cout << "\n";
            
            double area = figures_[i]->calculateArea();
            std::cout << "Площадь: " << area << "\n\n";
            
            totalArea += area;
        }
        
        std::cout << "Общая площадь всех фигур: " << totalArea << "\n";
    }
};

void createFigures(FigureCollection& collection) {
    int choice;
    
    std::cout << "\n=== Создание фигур ===\n";
    
    while(true) {
        std::cout << "\nВыберите тип фигуры:\n";
        std::cout << "1. Восьмиугольник\n";
        std::cout << "2. Треугольник\n";
        std::cout << "3. Квадрат\n";
        std::cout << "0. Завершить создание\n";
        std::cout << "Ваш выбор: ";
        std::cin >> choice;
        
        if(choice == 0) break;
        
        double centerX, centerY, radius;
        
        std::cout << "Введите координаты центра (x y): ";
        std::cin >> centerX >> centerY;
        
        std::cout << "Введите радиус: ";
        std::cin >> radius;
        
        switch(choice) {
            case 1:
                collection.addFigure(std::make_shared<Octagon>(centerX, centerY, radius));
                std::cout << "Восьмиугольник создан!\n";
                break;
                
            case 2:
                collection.addFigure(std::make_shared<Triangle>(centerX, centerY, radius));
                std::cout << "Треугольник создан!\n";
                break;
                
            case 3:
                collection.addFigure(std::make_shared<Square>(centerX, centerY, radius));
                std::cout << "Квадрат создан!\n";
                break;
                
            default:
                std::cout << "Неверный выбор! Попробуйте снова.\n";
        }
    }
}

int main() {
    FigureCollection figures;
    
    createFigures(figures);
    
    if(figures.count() > 0) {
        figures.printAll();
        
        std::cout << "\nХотите удалить фигуру? (1 - да, 0 - нет): ";
        int choice;
        std::cin >> choice;
        
        if(choice == 1 && figures.count() > 0) {
            size_t index;
            std::cout << "Введите номер фигуры для удаления (1-" << figures.count() << "): ";
            std::cin >> index;
            
            if(index >= 1 && index <= figures.count()) {
                figures.removeFigure(index - 1);
                std::cout << "Фигура удалена. Оставшиеся фигуры:\n";
                figures.printAll();
            }
        }
    } else {
        std::cout << "Фигуры не были созданы.\n";
    }
    
    return 0;
}
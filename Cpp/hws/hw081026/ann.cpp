#include <iostream>

class Superpower;

class LegoBlock {
private:
    int length_;
    int width_;
    int height_;
    int endurance_;

public:
    LegoBlock() : length_(1), width_(1), height_(1), endurance_(1){}

    LegoBlock(int length, int width, int height, int endurance)
        : length_(length), width_(width), height_(height), endurance_(endurance) {}

    int getLength() const { return length_; }
    int getWidth() const { return width_; }
    int getHeight() const { return height_; }
    int getEndurance_() const { return endurance_; }


    int volume() const {
        return length_ * width_ * height_;
    }

    LegoBlock operator+(const LegoBlock& other) const {
        if (length_ != other.length_ || width_ != other.width_) {
            return LegoBlock(length_, width_, height_, endurance_);
        }
        return LegoBlock(length_, width_, height_ + other.height_, endurance_);
    }

    bool operator<(const LegoBlock& other) const {
        return volume() < other.volume();
    }

    bool operator==(const LegoBlock& other) const {
        return length_ == other.length_
            && width_ == other.width_
            && height_ == other.height_;
    }

    bool operator!() const {
        return length_ == 0 || width_ == 0 || height_ == 0;
    }

    // убрал explicit
    operator int() const {
        return volume();
    }

    operator bool() const {
        return !(*this);
    }

    friend std::ostream& operator<<(std::ostream& out, const LegoBlock& block) {
        out << block.length_ << 'x' << block.width_ << 'x' << block.height_<< 'x' << block.endurance_;
        return out;
    }

    friend std::istream& operator>>(std::istream& in, LegoBlock& block) {
        in >> block.length_ >> block.width_ >> block.height_>> block.endurance_;
        return in;
    }

    friend LegoBlock operator+(const LegoBlock& block, const Superpower& power);

    friend LegoBlock operator+(LegoBlock block, Superpower power);
};

class Superpower {
private:
    int strength_;
    int duration_;

public:
    Superpower() : strength_(0), duration_(0) {}

    Superpower(int strength, int duration)
        : strength_(strength), duration_(duration) {}

    int getStrength() const { return strength_; }
    int getDuration() const { return duration_; }

    Superpower operator+(const Superpower& other) const {
        return Superpower(
            strength_ + other.strength_,
            duration_ + other.duration_
        );
    }

    Superpower operator-(const Superpower& other) const {
        int newStrength = strength_ - other.strength_;
        if (newStrength < 0) {
            newStrength = 0;
        }
        return Superpower(newStrength, duration_);
    }

    bool operator>(const Superpower& other) const {
        return strength_ > other.strength_;
    }

    bool operator==(const Superpower& other) const {
        return strength_ == other.strength_
            && duration_ == other.duration_;
    }

    Superpower& operator++() {
        ++strength_;
        return *this;
    }

    explicit operator int() const {
        return strength_;
    }

    explicit operator bool() const {
        return strength_ > 0;
    }

    friend std::istream& operator>>(std::istream& in, Superpower& power) {
        return in >> power.strength_ >> power.duration_;
    }

    friend std::ostream& operator<<(std::ostream& out, const Superpower& power) {
        return out << "Strength: " << power.strength_
                   << ", duration: " << power.duration_ << " min.";
    }

    friend LegoBlock operator+(const LegoBlock& block, const Superpower& power);

    friend LegoBlock operator+(LegoBlock block, Superpower power);
};

LegoBlock operator+(const LegoBlock& block, const Superpower& power) {
    return LegoBlock(block.length_, block.width_, block.height_, block.endurance_ + power.strength_);
}

LegoBlock operator+(LegoBlock block, Superpower power) {
    return LegoBlock(block.getLength(), block.getWidth(), block.getHeight(), block.getEndurance_() + power.getStrength());
}


int main() {
    LegoBlock block1(2, 3, 4, 5);
    LegoBlock block2(2, 3, 5,4);

    // block1 + 0; // неразрешимый вызов, так как не знает 0 как false или int(0)

    // std::cout << "Blocks: " << block1 << " and " << block2 << '\n';
    // std::cout << "Sum of blocks: " << block1 + block2 << '\n';
    // std::cout << "First block is smaller: " << (block1 < block2) << '\n';
    // std::cout << "Blocks are equal: " << (block1 == block2) << '\n';
    // std::cout << "Block is empty: " << !block1 << '\n';


    Superpower first(20, 5);
    Superpower second(35, 3);


    // Superpower * float(1.5);

    block1 + first;

    // Superpower combined = first + second;
    // Superpower weakened = second - first;

    // ++combined;

    // std::cout << "First superpower: " << first << '\n';
    // std::cout << "Combined superpower: " << combined << '\n';
    // std::cout << "Weakened superpower: " << weakened << '\n';

    // std::cout << "Is the second stronger than the first? "
    //           << (second > first) << '\n';

    // std::cout << "Are the superpowers equal? "
    //           << (first == second) << '\n';

    // std::cout << "Block + superpower: " << block1 + first << '\n';

    return 0;
}
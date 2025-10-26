#include <iostream>
#include <vector>
#include <memory>
#include <cmath>
using namespace std;

struct Vec3 {
    float x, y, z;

    Vec3(float x=0, float y=0, float z=0) : x(x), y(y), z(z) {}

    Vec3 operator-(const Vec3& other) const {
        return Vec3(x - other.x, y - other.y, z - other.z);
    }

    float dot(const Vec3& other) const {
        return x * other.x + y * other.y + z * other.z;
    }

    float length() const {
        return sqrt(x*x + y*y + z*z);
    }

    Vec3 normalize() const {
        float len = length();
        if (len == 0) return Vec3();
        return Vec3(x/len, y/len, z/len);
    }
};

class Lumiere {
public:
    virtual float intensite(const Vec3& position) const = 0;
    virtual ~Lumiere() = default;
};

class LumiereDirectionnelle : public Lumiere {
    Vec3 direction;
    float couleur;
public:
    LumiereDirectionnelle(const Vec3& dir, float c) : direction(dir.normalize()), couleur(c) {}

    float intensite(const Vec3&) const override {
        return couleur;
    }
};

class LumierePonctuelle : public Lumiere {
    Vec3 position;
    float attenuation;
public:
    LumierePonctuelle(const Vec3& pos, float att) : position(pos), attenuation(att) {}

    float intensite(const Vec3& point) const override {
        float distance = (position - point).length();
        return 1.0f / (1.0f + attenuation * distance * distance);
    }
};

class LumiereSpot : public Lumiere {
    Vec3 position;
    Vec3 direction;
    float angle;
public:
    LumiereSpot(const Vec3& pos, const Vec3& dir, float ang)
        : position(pos), direction(dir.normalize()), angle(ang) {}

    float intensite(const Vec3& point) const override {
        Vec3 dirToPoint = (point - position).normalize();
        float cosTheta = direction.dot(dirToPoint);
        if (cosTheta > cos(angle)) {
            return cosTheta;
        }
        return 0.0f;
    }
};

float calculerEclairage(const Vec3& point, const vector<unique_ptr<Lumiere>>& lumieres) {
    float total = 0.0f;
    for (const auto& l : lumieres) {
        total += l->intensite(point);
    }
    return total;
}

int main() {
    vector<unique_ptr<Lumiere>> lumieres;

    lumieres.push_back(make_unique<LumiereDirectionnelle>(Vec3(1, -1, 0), 0.8f));
    lumieres.push_back(make_unique<LumierePonctuelle>(Vec3(0, 5, 0), 0.1f));
    lumieres.push_back(make_unique<LumiereSpot>(Vec3(0, 0, 0), Vec3(0, -1, 0), 0.5f));

    vector<Vec3> points = {
        Vec3(0, 0, 0),
        Vec3(1, 1, 0),
        Vec3(-1, 0, 1)
    };

    for (const auto& p : points) {
        cout << "Eclairage au point (" << p.x << ", " << p.y << ", " << p.z << ") = "
             << calculerEclairage(p, lumieres) << endl;
    }

    return 0;
}

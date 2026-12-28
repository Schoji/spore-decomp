// Target file: src/game/SPGonzago/_at_00b40000.cpp (replaces everything from the marker "// @ 0x00b43290" to the
// closing brace of X::FUN_00b43290; the declarations above it stay as they are).
// Flags: /O2 /MD /Gy /TP /GS- /arch:SSE /fp:fast
// State: NOT a match. Same size as retail (1138), only "add esp, 0xc" near the end is two instructions too early.
// The unused locals d0..d4 in Multiply are a PROBE and must not go into src/game: see a5.md.
namespace inertia_update
{
struct Row
{
    float x, y, z;

    float&       operator[](int i) { return (&x)[i]; }
    const float& operator[](int i) const { return (&x)[i]; }
};

struct Matrix
{
    Row mRows[3];

    Matrix() {}
    Matrix(const Matrix& other)
    {
        mRows[0] = other.mRows[0];
        mRows[1] = other.mRows[1];
        mRows[2] = other.mRows[2];
    }
    Row&       operator[](int i) { return mRows[i]; }
    const Row& operator[](int i) const { return mRows[i]; }
};

struct Body
{
    char   pad00[0x5c];
    Matrix mLocal;        // +0x5c
    char   pad80[0xa4 - 0x80];
    Matrix mWorld;        // +0xa4
    char   padc8[0xf8 - 0xc8];
    Matrix mAxes;         // +0xf8
};

struct Rows
{
    RwVector3 mRows[3];
    Rows() {}
};

typedef rw::math::fpu::Matrix33Template<float, 0> RwMatrix;

inline float Invert(Matrix& out, const Matrix& in)
{
    float determinant;
    InvertScaled(reinterpret_cast<RwMatrix*>(&out), reinterpret_cast<const float (*)[3]>(&in), &determinant);
    return determinant;
}

inline float Element(const float* row, const Matrix& b, int j) { return row[0] * b[0][j] + row[1] * b[1][j] + row[2] * b[2][j]; }

inline Matrix Rotate(const Matrix& a, const Matrix& b)
{
    const Matrix& left = a;
    Matrix product;
    for (int i = 0; i < 3; ++i) {
        product[i][0] = Element(&a[i][0], b, 0);
        product[i][1] = Element(&a[i][0], b, 1);
        product[i][2] = Element(&a[i][0], b, 2);
    }
    return product;
}

inline Matrix Multiply(const Matrix& a, const Matrix& b)
{
    Matrix product;
    int d0 = 0, d1 = 0, d2 = 0, d3 = 0, d4 = 0;   // PROBE locals, see a5.md
    for (int i = 0; i < 3; ++i) {
        float* row = &product[i][0];
        row[0] = a[i][0] * b[0][0] + a[i][1] * b[1][0] + a[i][2] * b[2][0];
        row[1] = a[i][0] * b[0][1] + a[i][1] * b[1][1] + a[i][2] * b[2][1];
        row[2] = a[i][0] * b[0][2] + a[i][1] * b[1][2] + a[i][2] * b[2][2];
    }
    return product;
}

inline void CopyRows(Matrix& out, const Matrix& in)
{
    for (int i = 0; i < 3; ++i) {
        out[i].x = in[i].x;
        out[i].y = in[i].y;
        out[i].z = in[i].z;
    }
}
} // namespace inertia_update

// @ 0x00b43290
void X::FUN_00b43290()
{
    using namespace inertia_update;
    Body* self = reinterpret_cast<Body*>(this);

    Matrix rotation;
    As<cSpatialProxy*>(self)->GetMatrix(As<Matrix33*>(&rotation));
    Matrix inverse;
    Invert(inverse, rotation);

    const Matrix world = Multiply(Rotate(rotation, self->mLocal), inverse);
    self->mWorld = world;

    *reinterpret_cast<Rows*>(&self->mWorld) = ((Rows(__cdecl*)(const Matrix&, float))&ExtractMatrix33)(self->mWorld, As<cSpatialProxy*>(self)->GetInverseMass());
    CopyRows(self->mAxes, rotation);
}

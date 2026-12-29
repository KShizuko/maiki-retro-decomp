#include "CppUnitTest.h"
#include "d3dx8.h"
#include "d3dx8math.h"
#include <stddef.h>
#include <string.h>
#include <math.h>
#include <float.h>
#include <wchar.h>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(D3DXVECTOR2) == 8, "");
static_assert(sizeof(D3DXVECTOR3) == 12, "");
static_assert(sizeof(D3DXVECTOR4) == 16, "");
static_assert(sizeof(D3DXMATRIX) == 64, "");
static_assert(sizeof(D3DXMATRIXA16) == 64, "");
static_assert(__alignof(D3DXMATRIXA16) == 4, "");
static_assert(sizeof(D3DXQUATERNION) == 16, "");
static_assert(sizeof(D3DXPLANE) == 16, "");
static_assert(sizeof(D3DXCOLOR) == 16, "");
static_assert(sizeof(D3DXIMAGE_INFO) == 28, "");

namespace
{
    const double PI = 3.14159265358979323846;

    bool Near(double expected, double actual, double magnitude)
    {
        const double diff = fabs(expected - actual);
        double scale = fabs(expected) > fabs(actual) ? fabs(expected) : fabs(actual);
        if (magnitude > scale)
            scale = magnitude;
        return diff <= 1e-5 * scale + 1e-6;
    }

    void CheckNear(double expected, double actual, const wchar_t* what, double magnitude = 0.0)
    {
        if (!Near(expected, actual, magnitude))
        {
            wchar_t msg[256];
            swprintf_s(msg, L"%ls: expected %.9g, got %.9g", what, expected, actual);
            Assert::Fail(msg);
        }
    }

    struct M4 { double m[4][4]; };

    M4 Identity4()
    {
        M4 r;
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                r.m[i][j] = i == j ? 1.0 : 0.0;
        return r;
    }

    M4 FromX(const D3DXMATRIX& x)
    {
        M4 r;
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                r.m[i][j] = x.m[i][j];
        return r;
    }

    M4 Mul(const M4& a, const M4& b)
    {
        M4 r;
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
            {
                double s = 0;
                for (int k = 0; k < 4; k++)
                    s += a.m[i][k] * b.m[k][j];
                r.m[i][j] = s;
            }
        return r;
    }

    double Invert(const M4& a, M4& inv)
    {
        double w[4][8];
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
            {
                w[i][j] = a.m[i][j];
                w[i][j + 4] = i == j ? 1.0 : 0.0;
            }
        double det = 1.0;
        for (int c = 0; c < 4; c++)
        {
            int p = c;
            for (int r = c + 1; r < 4; r++)
                if (fabs(w[r][c]) > fabs(w[p][c]))
                    p = r;
            if (w[p][c] == 0.0)
                return 0.0;
            if (p != c)
            {
                for (int j = 0; j < 8; j++) { double t = w[c][j]; w[c][j] = w[p][j]; w[p][j] = t; }
                det = -det;
            }
            det *= w[c][c];
            const double d = w[c][c];
            for (int j = 0; j < 8; j++) w[c][j] /= d;
            for (int r = 0; r < 4; r++)
                if (r != c)
                {
                    const double f = w[r][c];
                    for (int j = 0; j < 8; j++) w[r][j] -= f * w[c][j];
                }
        }
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                inv.m[i][j] = w[i][j + 4];
        return det;
    }

    void CheckMatrix(const M4& expected, const D3DXMATRIX& actual, const wchar_t* what, double magnitude = 0.0)
    {
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
            {
                wchar_t name[128];
                swprintf_s(name, L"%ls _%d%d", what, i + 1, j + 1);
                CheckNear(expected.m[i][j], actual.m[i][j], name, magnitude);
            }
    }

    void CheckVec3(double x, double y, double z, const D3DXVECTOR3& v, const wchar_t* what, double magnitude = 0.0)
    {
        wchar_t name[128];
        swprintf_s(name, L"%ls .x", what); CheckNear(x, v.x, name, magnitude);
        swprintf_s(name, L"%ls .y", what); CheckNear(y, v.y, name, magnitude);
        swprintf_s(name, L"%ls .z", what); CheckNear(z, v.z, name, magnitude);
    }

    D3DXMATRIX General()
    {
        return D3DXMATRIX(2.0f, 0.5f, -1.0f, 0.25f,
                          1.5f, 3.0f, 0.75f, -0.5f,
                          -0.25f, 1.0f, 4.0f, 0.125f,
                          3.0f, -2.0f, 1.0f, 1.5f);
    }

    D3DXMATRIX Other()
    {
        return D3DXMATRIX(0.5f, -1.0f, 2.0f, 0.0f,
                          1.0f, 0.25f, -0.5f, 1.0f,
                          -2.0f, 0.75f, 1.0f, 0.5f,
                          0.25f, 3.0f, -1.5f, 2.0f);
    }

    void Fill(D3DXMATRIX& m, float v)
    {
        for (int i = 0; i < 16; i++)
            (&m._11)[i] = v + (float) i;
    }

    void Normalize3(double v[3])
    {
        const double l = sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
        v[0] /= l; v[1] /= l; v[2] /= l;
    }

    void Cross3(const double a[3], const double b[3], double r[3])
    {
        r[0] = a[1] * b[2] - a[2] * b[1];
        r[1] = a[2] * b[0] - a[0] * b[2];
        r[2] = a[0] * b[1] - a[1] * b[0];
    }

    double Dot3(const double a[3], const double b[3])
    {
        return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
    }

    void Transform4(const M4& m, double x, double y, double z, double r[4])
    {
        for (int j = 0; j < 4; j++)
            r[j] = x * m.m[0][j] + y * m.m[1][j] + z * m.m[2][j] + m.m[3][j];
    }

    M4 AxisRotation(double x, double y, double z, double a)
    {
        const double c = cos(a), s = sin(a), t = 1.0 - c;
        M4 r = Identity4();
        r.m[0][0] = t * x * x + c;     r.m[0][1] = t * x * y + s * z; r.m[0][2] = t * x * z - s * y;
        r.m[1][0] = t * x * y - s * z; r.m[1][1] = t * y * y + c;     r.m[1][2] = t * y * z + s * x;
        r.m[2][0] = t * x * z + s * y; r.m[2][1] = t * y * z - s * x; r.m[2][2] = t * z * z + c;
        return r;
    }
}

TEST_CLASS(d3dx8math)
{
public:
    TEST_METHOD(Layouts)
    {
        Assert::AreEqual((size_t) 0, offsetof(D3DXMATRIX, _11));
        Assert::AreEqual((size_t) 4, offsetof(D3DXMATRIX, _12));
        Assert::AreEqual((size_t) 16, offsetof(D3DXMATRIX, _21));
        Assert::AreEqual((size_t) 48, offsetof(D3DXMATRIX, _41));
        Assert::AreEqual((size_t) 60, offsetof(D3DXMATRIX, _44));
        Assert::AreEqual((size_t) 8, offsetof(D3DXVECTOR3, z));
        Assert::AreEqual((size_t) 12, offsetof(D3DXVECTOR4, w));
        Assert::AreEqual((size_t) 12, offsetof(D3DXQUATERNION, w));
        Assert::AreEqual((size_t) 12, offsetof(D3DXPLANE, d));
        Assert::AreEqual((size_t) 0, offsetof(D3DXCOLOR, r));
        Assert::AreEqual((size_t) 12, offsetof(D3DXCOLOR, a));
        Assert::AreEqual((size_t) 12, offsetof(D3DXIMAGE_INFO, MipLevels));
        Assert::AreEqual((size_t) 16, offsetof(D3DXIMAGE_INFO, Format));
        Assert::AreEqual((size_t) 20, offsetof(D3DXIMAGE_INFO, ResourceType));
        Assert::AreEqual((size_t) 24, offsetof(D3DXIMAGE_INFO, ImageFileFormat));
        struct Embed { char c; D3DXMATRIXA16 m; };
        Assert::AreEqual((size_t) 4, offsetof(Embed, m));
        Assert::AreEqual((size_t) 68, sizeof(Embed));
        D3DXVECTOR3 v(1.0f, 2.0f, 3.0f);
        const D3DVECTOR* pv = &v;
        Assert::AreEqual(3.0f, pv->z);
        D3DXMATRIX m = General();
        const D3DMATRIX* pm = &m;
        Assert::AreEqual(-0.5f, pm->_24);
    }

    TEST_METHOD(PiAndToRadian)
    {
        Assert::AreEqual(3.141592654f, D3DX_PI);
        CheckNear(PI, D3DXToRadian(180.0f), L"180 degrees");
        CheckNear(PI / 4.0, D3DXToRadian(45.0f), L"45 degrees");
        CheckNear(-PI / 2.0, D3DXToRadian(-90.0f), L"-90 degrees");
        const float f = D3DXToRadian(30);
        CheckNear(PI / 6.0, f, L"30 (int)");
    }

    TEST_METHOD(Vector3Operators)
    {
        D3DXVECTOR3 a(1.0f, -2.0f, 3.5f), b(0.5f, 4.0f, -1.0f);
        CheckVec3(1.0, -2.0, 3.5, a, L"constructor");
        CheckVec3(1.5, 2.0, 2.5, a + b, L"a + b");
        CheckVec3(0.5, -6.0, 4.5, a - b, L"a - b");
        CheckVec3(2.0, -4.0, 7.0, a * 2.0f, L"a * 2");
        CheckVec3(2.0, -4.0, 7.0, 2.0f * a, L"2 * a");
        CheckVec3(0.25, 2.0, -0.5, b / 2.0f, L"b / 2");
        CheckVec3(-1.0, 2.0, -3.5, -a, L"-a");
        D3DXVECTOR3 c = a;
        c += b;
        CheckVec3(1.5, 2.0, 2.5, c, L"+=");
        c -= b;
        CheckVec3(1.0, -2.0, 3.5, c, L"-=");
        Assert::IsTrue(c == a ? true : false);
        Assert::IsFalse(c != a ? true : false);
        Assert::IsTrue(c != b ? true : false);
    }

    TEST_METHOD(MatrixCopyAndOperators)
    {
        const D3DXMATRIX g = General();
        D3DXMATRIX copy(g);
        Assert::AreEqual(0, memcmp(&copy, &g, sizeof(D3DXMATRIX)));
        D3DXMATRIX assigned;
        Fill(assigned, 100.0f);
        assigned = g;
        Assert::AreEqual(0, memcmp(&assigned, &g, sizeof(D3DXMATRIX)));
        D3DXMATRIXA16 a16;
        Fill(a16, 200.0f);
        a16 = g;
        Assert::AreEqual(0, memcmp(&a16, &g, sizeof(D3DXMATRIX)));
        D3DXMATRIXA16 a16copy(g);
        Assert::AreEqual(0, memcmp(&a16copy, &g, sizeof(D3DXMATRIX)));
        Assert::AreEqual(-0.25f, g(2, 0));
        CheckMatrix(Mul(FromX(g), FromX(Other())), g * Other(), L"operator *");
        D3DXMATRIX p = g;
        p *= Other();
        CheckMatrix(Mul(FromX(g), FromX(Other())), p, L"operator *=");
    }

    TEST_METHOD(MatrixIdentity)
    {
        D3DXMATRIX m;
        Fill(m, 7.0f);
        Assert::IsTrue(D3DXMatrixIdentity(&m) == &m);
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                Assert::AreEqual(i == j ? 1.0f : 0.0f, m.m[i][j]);
    }

    TEST_METHOD(MatrixMultiply)
    {
        const D3DXMATRIX a = General(), b = Other();
        const M4 expected = Mul(FromX(a), FromX(b));
        D3DXMATRIX out;
        Assert::IsTrue(D3DXMatrixMultiply(&out, &a, &b) == &out);
        CheckMatrix(expected, out, L"M1 * M2");
        D3DXMATRIX m1 = a;
        D3DXMatrixMultiply(&m1, &m1, &b);
        CheckMatrix(expected, m1, L"pOut == M1");
        D3DXMATRIX m2 = b;
        D3DXMatrixMultiply(&m2, &a, &m2);
        CheckMatrix(expected, m2, L"pOut == M2");
        D3DXMATRIX t, r, tr;
        D3DXMatrixTranslation(&t, 1.0f, 0.0f, 0.0f);
        D3DXMatrixRotationZ(&r, (float) (PI / 2.0));
        D3DXMatrixMultiply(&tr, &t, &r);
        D3DXVECTOR3 p(0.0f, 0.0f, 0.0f), q;
        D3DXVec3TransformCoord(&q, &p, &tr);
        CheckVec3(0.0, 1.0, 0.0, q, L"translate then rotate");
    }

    TEST_METHOD(MatrixInverse)
    {
        const D3DXMATRIX a = General();
        M4 expectedInv;
        const double expectedDet = Invert(FromX(a), expectedInv);
        Assert::IsTrue(fabs(expectedDet) > 1.0, L"the test matrix is well conditioned");
        D3DXMATRIX inv;
        float det = 0.0f;
        Assert::IsTrue(D3DXMatrixInverse(&inv, &det, &a) == &inv);
        CheckNear(expectedDet, det, L"determinant");
        CheckMatrix(expectedInv, inv, L"inverse", 1.0);
        D3DXMATRIX prod;
        D3DXMatrixMultiply(&prod, &inv, &a);
        CheckMatrix(Identity4(), prod, L"inverse * M", 10.0);
        D3DXMATRIX inPlace = a;
        Assert::IsTrue(D3DXMatrixInverse(&inPlace, NULL, &inPlace) == &inPlace);
        CheckMatrix(expectedInv, inPlace, L"in place", 1.0);
        D3DXMATRIX t, ti;
        D3DXMatrixTranslation(&t, 3.0f, -4.0f, 5.0f);
        D3DXMatrixInverse(&ti, NULL, &t);
        M4 e = Identity4();
        e.m[3][0] = -3.0; e.m[3][1] = 4.0; e.m[3][2] = -5.0;
        CheckMatrix(e, ti, L"translation");
        D3DXMATRIX s = General();
        s._31 = 2.0f * s._11; s._32 = 2.0f * s._12; s._33 = 2.0f * s._13; s._34 = 2.0f * s._14;
        D3DXMATRIX sentinel;
        Fill(sentinel, 50.0f);
        D3DXMATRIX out = sentinel;
        float sdet = 99.0f;
        Assert::IsTrue(D3DXMatrixInverse(&out, &sdet, &s) == NULL);
        Assert::AreEqual(0, memcmp(&out, &sentinel, sizeof(D3DXMATRIX)));
        CheckNear(0.0, sdet, L"singular determinant");
        D3DXMATRIX n = General();
        n._22 = sqrtf(-1.0f);
        out = sentinel;
        Assert::IsTrue(D3DXMatrixInverse(&out, NULL, &n) == NULL);
        Assert::AreEqual(0, memcmp(&out, &sentinel, sizeof(D3DXMATRIX)));
    }

    TEST_METHOD(MatrixScaling)
    {
        D3DXMATRIX m;
        Fill(m, 9.0f);
        Assert::IsTrue(D3DXMatrixScaling(&m, 2.0f, -3.0f, 0.5f) == &m);
        M4 e = Identity4();
        e.m[0][0] = 2.0; e.m[1][1] = -3.0; e.m[2][2] = 0.5;
        CheckMatrix(e, m, L"scaling");
    }

    TEST_METHOD(MatrixTranslation)
    {
        D3DXMATRIX m;
        Fill(m, 9.0f);
        Assert::IsTrue(D3DXMatrixTranslation(&m, 1.5f, -2.0f, 8.0f) == &m);
        M4 e = Identity4();
        e.m[3][0] = 1.5; e.m[3][1] = -2.0; e.m[3][2] = 8.0;
        CheckMatrix(e, m, L"translation");
        D3DXVECTOR3 p(1.0f, 1.0f, 1.0f), q;
        D3DXVec3TransformCoord(&q, &p, &m);
        CheckVec3(2.5, -1.0, 9.0, q, L"a point moved");
    }

    TEST_METHOD(MatrixRotationX)
    {
        const double a = 0.7;
        D3DXMATRIX m;
        Assert::IsTrue(D3DXMatrixRotationX(&m, (float) a) == &m);
        M4 e = Identity4();
        e.m[1][1] = cos(a); e.m[1][2] = sin(a); e.m[2][1] = -sin(a); e.m[2][2] = cos(a);
        CheckMatrix(e, m, L"RotationX");
        D3DXMatrixRotationX(&m, (float) (PI / 2.0));
        D3DXVECTOR3 p(0.0f, 1.0f, 0.0f), q;
        D3DXVec3TransformCoord(&q, &p, &m);
        CheckVec3(0.0, 0.0, 1.0, q, L"+y by 90 degrees");
    }

    TEST_METHOD(MatrixRotationY)
    {
        const double a = -1.1;
        D3DXMATRIX m;
        Assert::IsTrue(D3DXMatrixRotationY(&m, (float) a) == &m);
        M4 e = Identity4();
        e.m[0][0] = cos(a); e.m[0][2] = -sin(a); e.m[2][0] = sin(a); e.m[2][2] = cos(a);
        CheckMatrix(e, m, L"RotationY");
        D3DXMatrixRotationY(&m, (float) (PI / 2.0));
        D3DXVECTOR3 p(0.0f, 0.0f, 1.0f), q;
        D3DXVec3TransformCoord(&q, &p, &m);
        CheckVec3(1.0, 0.0, 0.0, q, L"+z by 90 degrees");
    }

    TEST_METHOD(MatrixRotationZ)
    {
        const double a = 2.3;
        D3DXMATRIX m;
        Assert::IsTrue(D3DXMatrixRotationZ(&m, (float) a) == &m);
        M4 e = Identity4();
        e.m[0][0] = cos(a); e.m[0][1] = sin(a); e.m[1][0] = -sin(a); e.m[1][1] = cos(a);
        CheckMatrix(e, m, L"RotationZ");
        D3DXMatrixRotationZ(&m, (float) (PI / 2.0));
        D3DXVECTOR3 p(1.0f, 0.0f, 0.0f), q;
        D3DXVec3TransformCoord(&q, &p, &m);
        CheckVec3(0.0, 1.0, 0.0, q, L"+x by 90 degrees");
    }

    TEST_METHOD(MatrixRotationAxis)
    {
        const double a = 0.9;
        double axis[3] = { 1.0, 2.0, 3.0 };
        D3DXVECTOR3 v(1.0f, 2.0f, 3.0f);
        Normalize3(axis);
        D3DXMATRIX m;
        Assert::IsTrue(D3DXMatrixRotationAxis(&m, &v, (float) a) == &m);
        CheckMatrix(AxisRotation(axis[0], axis[1], axis[2], a), m, L"axis (1, 2, 3)");
        D3DXVECTOR3 y2(0.0f, 2.0f, 0.0f);
        D3DXMATRIX ry;
        D3DXMatrixRotationAxis(&m, &y2, (float) a);
        D3DXMatrixRotationY(&ry, (float) a);
        CheckMatrix(FromX(ry), m, L"axis (0, 2, 0)");
        D3DXVECTOR3 zero(0.0f, 0.0f, 0.0f);
        D3DXMatrixRotationAxis(&m, &zero, (float) a);
        M4 e = Identity4();
        e.m[0][0] = e.m[1][1] = e.m[2][2] = cos(a);
        CheckMatrix(e, m, L"zero axis");
    }

    TEST_METHOD(MatrixRotationQuaternion)
    {
        const double x = 0.1, y = -0.2, z = 0.3, w = 0.8;
        D3DXQUATERNION q((float) x, (float) y, (float) z, (float) w);
        D3DXMATRIX m;
        Assert::IsTrue(D3DXMatrixRotationQuaternion(&m, &q) == &m);
        M4 e = Identity4();
        e.m[0][0] = 1 - 2 * (y * y + z * z); e.m[0][1] = 2 * (x * y + z * w); e.m[0][2] = 2 * (x * z - y * w);
        e.m[1][0] = 2 * (x * y - z * w); e.m[1][1] = 1 - 2 * (x * x + z * z); e.m[1][2] = 2 * (y * z + x * w);
        e.m[2][0] = 2 * (x * z + y * w); e.m[2][1] = 2 * (y * z - x * w); e.m[2][2] = 1 - 2 * (x * x + y * y);
        CheckMatrix(e, m, L"quaternion");
        const float h = (float) sin(PI / 4.0);
        D3DXQUATERNION qy(0.0f, h, 0.0f, h);
        D3DXMATRIX ry;
        D3DXMatrixRotationQuaternion(&m, &qy);
        D3DXMatrixRotationY(&ry, (float) (PI / 2.0));
        CheckMatrix(FromX(ry), m, L"90 degrees about y");
    }

    TEST_METHOD(MatrixLookAtLH)
    {
        const double eye[3] = { 1.0, 5.0, -3.0 }, at[3] = { 4.0, 1.0, 2.0 }, up[3] = { 0.0, 1.0, 0.0 };
        double zx[3] = { at[0] - eye[0], at[1] - eye[1], at[2] - eye[2] }, xx[3], yx[3];
        Normalize3(zx);
        Cross3(up, zx, xx);
        Normalize3(xx);
        Cross3(zx, xx, yx);
        M4 e;
        for (int i = 0; i < 3; i++)
        {
            e.m[i][0] = xx[i]; e.m[i][1] = yx[i]; e.m[i][2] = zx[i]; e.m[i][3] = 0.0;
        }
        e.m[3][0] = -Dot3(xx, eye); e.m[3][1] = -Dot3(yx, eye); e.m[3][2] = -Dot3(zx, eye); e.m[3][3] = 1.0;
        D3DXVECTOR3 vEye((float) eye[0], (float) eye[1], (float) eye[2]), vAt((float) at[0], (float) at[1], (float) at[2]);
        D3DXVECTOR3 vUp(0.0f, 1.0f, 0.0f);
        D3DXMATRIX m;
        Assert::IsTrue(D3DXMatrixLookAtLH(&m, &vEye, &vAt, &vUp) == &m);
        CheckMatrix(e, m, L"LookAtLH");
        D3DXVECTOR3 q;
        D3DXVec3TransformCoord(&q, &vEye, &m);
        CheckVec3(0.0, 0.0, 0.0, q, L"eye", 10.0);
        D3DXVec3TransformCoord(&q, &vAt, &m);
        CheckVec3(0.0, 0.0, sqrt(9.0 + 16.0 + 25.0), q, L"at");
    }

    TEST_METHOD(MatrixPerspectiveFovLH)
    {
        const double fov = PI / 3.0, aspect = 4.0 / 3.0, zn = 10.0, zf = 5000.0;
        const double ys = 1.0 / tan(fov / 2.0), xs = ys / aspect;
        M4 e;
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                e.m[i][j] = 0.0;
        e.m[0][0] = xs; e.m[1][1] = ys; e.m[2][2] = zf / (zf - zn); e.m[2][3] = 1.0; e.m[3][2] = -zn * zf / (zf - zn);
        D3DXMATRIX m;
        Assert::IsTrue(D3DXMatrixPerspectiveFovLH(&m, (float) fov, (float) aspect, (float) zn, (float) zf) == &m);
        CheckMatrix(e, m, L"PerspectiveFovLH");
        D3DXVECTOR3 pn(0.0f, 0.0f, (float) zn), pf(0.0f, 0.0f, (float) zf), q;
        D3DXVec3TransformCoord(&q, &pn, &m);
        CheckNear(0.0, q.z, L"near depth");
        D3DXVec3TransformCoord(&q, &pf, &m);
        CheckNear(1.0, q.z, L"far depth");
    }

    TEST_METHOD(MatrixOrthoLH)
    {
        const double w = 800.0, h = 600.0, zn = -100.0, zf = 1000.0;
        M4 e = Identity4();
        e.m[0][0] = 2.0 / w; e.m[1][1] = 2.0 / h; e.m[2][2] = 1.0 / (zf - zn); e.m[3][2] = zn / (zn - zf);
        D3DXMATRIX m;
        Assert::IsTrue(D3DXMatrixOrthoLH(&m, (float) w, (float) h, (float) zn, (float) zf) == &m);
        CheckMatrix(e, m, L"OrthoLH");
    }

    TEST_METHOD(MatrixShadow)
    {
        const D3DXPLANE plane(0.0f, 2.0f, 0.0f, -2.0f);
        const D3DXVECTOR4 point(0.0f, 5.0f, 0.0f, 1.0f);
        const double P[4] = { 0.0, 1.0, 0.0, -1.0 }, L[4] = { 0.0, 5.0, 0.0, 1.0 };
        const double d = P[0] * L[0] + P[1] * L[1] + P[2] * L[2] + P[3] * L[3];
        M4 e;
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                e.m[i][j] = (i == j ? d : 0.0) - P[i] * L[j];
        D3DXMATRIX m;
        Assert::IsTrue(D3DXMatrixShadow(&m, &point, &plane) == &m);
        CheckMatrix(e, m, L"point light");
        double r[4];
        Transform4(FromX(m), 1.0, 3.0, 2.0, r);
        Assert::IsTrue(r[3] > 0.0, L"w positive");
        CheckNear(2.0, r[0] / r[3], L"point light: x");
        CheckNear(1.0, r[1] / r[3], L"point light: y");
        CheckNear(4.0, r[2] / r[3], L"point light: z");
        const D3DXVECTOR4 dir(0.0f, 1.0f, 0.0f, 0.0f);
        const double Ld[4] = { 0.0, 1.0, 0.0, 0.0 };
        const double dd = P[1] * Ld[1];
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                e.m[i][j] = (i == j ? dd : 0.0) - P[i] * Ld[j];
        D3DXMatrixShadow(&m, &dir, &plane);
        CheckMatrix(e, m, L"directional light");
        Transform4(FromX(m), 1.0, 3.0, 2.0, r);
        Assert::IsTrue(r[3] > 0.0, L"w positive (directional)");
        CheckNear(1.0, r[0] / r[3], L"directional: x");
        CheckNear(1.0, r[1] / r[3], L"directional: y");
        CheckNear(2.0, r[2] / r[3], L"directional: z");
    }

    TEST_METHOD(Vec3Length)
    {
        D3DXVECTOR3 v(2.0f, -3.0f, 6.0f);
        CheckNear(7.0, D3DXVec3Length(&v), L"(2, -3, 6)");
        D3DXVECTOR3 z(0.0f, 0.0f, 0.0f);
        Assert::AreEqual(0.0f, D3DXVec3Length(&z));
    }

    TEST_METHOD(Vec3Dot)
    {
        D3DXVECTOR3 a(1.0f, -2.0f, 3.0f), b(4.0f, 5.0f, -0.5f);
        CheckNear(4.0 - 10.0 - 1.5, D3DXVec3Dot(&a, &b), L"dot");
    }

    TEST_METHOD(Vec3Cross)
    {
        D3DXVECTOR3 x(1.0f, 0.0f, 0.0f), y(0.0f, 1.0f, 0.0f), out;
        Assert::IsTrue(D3DXVec3Cross(&out, &x, &y) == &out);
        CheckVec3(0.0, 0.0, 1.0, out, L"x cross y");
        const D3DXVECTOR3 a(1.0f, -2.0f, 3.0f), b(4.0f, 5.0f, -0.5f);
        const double ex = (-2.0) * (-0.5) - 3.0 * 5.0, ey = 3.0 * 4.0 - 1.0 * (-0.5), ez = 1.0 * 5.0 - (-2.0) * 4.0;
        D3DXVec3Cross(&out, &a, &b);
        CheckVec3(ex, ey, ez, out, L"a cross b");
        D3DXVECTOR3 a1 = a;
        D3DXVec3Cross(&a1, &a1, &b);
        CheckVec3(ex, ey, ez, a1, L"pOut == V1");
        D3DXVECTOR3 b1 = b;
        D3DXVec3Cross(&b1, &a, &b1);
        CheckVec3(ex, ey, ez, b1, L"pOut == V2");
    }

    TEST_METHOD(Vec3Add)
    {
        D3DXVECTOR3 a(1.0f, -2.0f, 3.0f), b(0.5f, 0.25f, -4.0f), out;
        Assert::IsTrue(D3DXVec3Add(&out, &a, &b) == &out);
        CheckVec3(1.5, -1.75, -1.0, out, L"add");
        D3DXVec3Add(&a, &a, &b);
        CheckVec3(1.5, -1.75, -1.0, a, L"pOut == V1");
    }

    TEST_METHOD(Vec3Subtract)
    {
        D3DXVECTOR3 a(1.0f, -2.0f, 3.0f), b(0.5f, 0.25f, -4.0f), out;
        Assert::IsTrue(D3DXVec3Subtract(&out, &a, &b) == &out);
        CheckVec3(0.5, -2.25, 7.0, out, L"subtract");
    }

    TEST_METHOD(Vec3Scale)
    {
        D3DXVECTOR3 a(1.0f, -2.0f, 3.0f), out;
        Assert::IsTrue(D3DXVec3Scale(&out, &a, -1.5f) == &out);
        CheckVec3(-1.5, 3.0, -4.5, out, L"scale");
    }

    TEST_METHOD(Vec3Lerp)
    {
        const D3DXVECTOR3 a(1.0f, -2.0f, 3.0f), b(5.0f, 2.0f, -1.0f);
        D3DXVECTOR3 out;
        Assert::IsTrue(D3DXVec3Lerp(&out, &a, &b, 0.25f) == &out);
        CheckVec3(2.0, -1.0, 2.0, out, L"s = 0.25");
        D3DXVec3Lerp(&out, &a, &b, 0.0f);
        CheckVec3(1.0, -2.0, 3.0, out, L"s = 0");
        D3DXVec3Lerp(&out, &a, &b, 1.0f);
        CheckVec3(5.0, 2.0, -1.0, out, L"s = 1");
        D3DXVec3Lerp(&out, &a, &b, 1.5f);
        CheckVec3(7.0, 4.0, -3.0, out, L"s = 1.5");
        D3DXVECTOR3 a1 = a;
        D3DXVec3Lerp(&a1, &a1, &b, 0.5f);
        CheckVec3(3.0, 0.0, 1.0, a1, L"pOut == V1");
    }

    TEST_METHOD(Vec3Normalize)
    {
        D3DXVECTOR3 v(3.0f, 0.0f, -4.0f), out;
        Assert::IsTrue(D3DXVec3Normalize(&out, &v) == &out);
        CheckVec3(0.6, 0.0, -0.8, out, L"(3, 0, -4)");
        D3DXVECTOR3 w(1.0f, 2.0f, 2.0f);
        D3DXVec3Normalize(&w, &w);
        CheckVec3(1.0 / 3.0, 2.0 / 3.0, 2.0 / 3.0, w, L"in place");
        D3DXVECTOR3 zero(0.0f, 0.0f, 0.0f);
        out = D3DXVECTOR3(9.0f, 9.0f, 9.0f);
        D3DXVec3Normalize(&out, &zero);
        CheckVec3(0.0, 0.0, 0.0, out, L"zero");
        D3DXVECTOR3 tiny(1.0e-7f, 0.0f, 0.0f);
        out = D3DXVECTOR3(9.0f, 9.0f, 9.0f);
        D3DXVec3Normalize(&out, &tiny);
        CheckVec3(0.0, 0.0, 0.0, out, L"below the threshold");
        D3DXVECTOR3 shortOne(2.0e-7f, 0.0f, 0.0f);
        D3DXVec3Normalize(&out, &shortOne);
        CheckVec3(1.0, 0.0, 0.0, out, L"above the threshold");
    }

    TEST_METHOD(Vec3TransformCoord)
    {
        const D3DXMATRIX m = General();
        double r[4];
        Transform4(FromX(m), 1.5, -2.0, 0.5, r);
        Assert::IsTrue(fabs(r[3] - 1.0) > 0.5, L"w' is not 1");
        D3DXVECTOR3 v(1.5f, -2.0f, 0.5f), out;
        Assert::IsTrue(D3DXVec3TransformCoord(&out, &v, &m) == &out);
        CheckVec3(r[0] / r[3], r[1] / r[3], r[2] / r[3], out, L"divided by w");
        D3DXVec3TransformCoord(&v, &v, &m);
        CheckVec3(r[0] / r[3], r[1] / r[3], r[2] / r[3], v, L"in place");
    }

    TEST_METHOD(Vec3Project)
    {
        D3DVIEWPORT9 vp;
        vp.X = 10; vp.Y = 20; vp.Width = 640; vp.Height = 480; vp.MinZ = 0.0f; vp.MaxZ = 1.0f;
        D3DXMATRIX world, view, proj;
        D3DXMatrixRotationY(&world, 0.4f);
        world._41 = 1.0f; world._42 = 2.0f; world._43 = 3.0f;
        D3DXVECTOR3 eye(0.0f, 10.0f, -30.0f), at(0.0f, 0.0f, 0.0f), up(0.0f, 1.0f, 0.0f);
        D3DXMatrixLookAtLH(&view, &eye, &at, &up);
        D3DXMatrixPerspectiveFovLH(&proj, (float) (PI / 4.0), 640.0f / 480.0f, 1.0f, 1000.0f);
        const M4 all = Mul(Mul(FromX(world), FromX(view)), FromX(proj));
        double r[4];
        Transform4(all, 2.0, -1.0, 4.0, r);
        const double x = r[0] / r[3], y = r[1] / r[3], z = r[2] / r[3];
        D3DXVECTOR3 v(2.0f, -1.0f, 4.0f), out;
        Assert::IsTrue(D3DXVec3Project(&out, &v, &vp, &proj, &view, &world) == &out);
        CheckVec3(10.0 + (1.0 + x) * 320.0, 20.0 + (1.0 - y) * 240.0, z, out, L"project");
        Transform4(Mul(FromX(view), FromX(proj)), 2.0, -1.0, 4.0, r);
        D3DXVec3Project(&out, &v, &vp, &proj, &view, NULL);
        CheckVec3(10.0 + (1.0 + r[0] / r[3]) * 320.0, 20.0 + (1.0 - r[1] / r[3]) * 240.0, r[2] / r[3], out, L"NULL world");
        vp.MinZ = 0.25f; vp.MaxZ = 0.75f;
        D3DXVECTOR3 c(0.5f, 0.5f, 0.5f);
        D3DXVec3Project(&out, &c, &vp, NULL, NULL, NULL);
        CheckVec3(10.0 + 1.5 * 320.0, 20.0 + 0.5 * 240.0, 0.25 + 0.5 * 0.5, out, L"no matrices");
    }

    TEST_METHOD(PlaneFromPointNormal)
    {
        D3DXVECTOR3 p(1.0f, 2.0f, 3.0f), n(0.0f, 2.0f, 1.0f);
        D3DXPLANE plane;
        Assert::IsTrue(D3DXPlaneFromPointNormal(&plane, &p, &n) == &plane);
        CheckNear(0.0, plane.a, L"a");
        CheckNear(2.0, plane.b, L"b");
        CheckNear(1.0, plane.c, L"c");
        CheckNear(-7.0, plane.d, L"d");
    }

    TEST_METHOD(PlaneIntersectLine)
    {
        D3DXVECTOR3 p(0.0f, 1.0f, 0.0f), n(0.0f, 1.0f, 0.0f);
        D3DXPLANE plane;
        D3DXPlaneFromPointNormal(&plane, &p, &n);
        D3DXVECTOR3 v1(0.0f, 0.0f, 0.0f), v2(2.0f, 4.0f, -1.0f), out;
        Assert::IsTrue(D3DXPlaneIntersectLine(&out, &plane, &v1, &v2) == &out);
        CheckVec3(0.5, 1.0, -0.25, out, L"crossing");
        D3DXVECTOR3 v3(1.0f, 0.5f, 1.0f);
        D3DXPlaneIntersectLine(&out, &plane, &v1, &v3);
        CheckVec3(2.0, 1.0, 2.0, out, L"beyond the segment");
        D3DXVECTOR3 v2a = v2;
        Assert::IsTrue(D3DXPlaneIntersectLine(&v2a, &plane, &v1, &v2a) == &v2a);
        CheckVec3(0.5, 1.0, -0.25, v2a, L"pOut == V2");
        D3DXVECTOR3 h1(0.0f, 3.0f, 0.0f), h2(5.0f, 3.0f, -2.0f);
        out = D3DXVECTOR3(7.0f, 8.0f, 9.0f);
        Assert::IsTrue(D3DXPlaneIntersectLine(&out, &plane, &h1, &h2) == NULL);
        CheckVec3(7.0, 8.0, 9.0, out, L"parallel: untouched");
    }

    TEST_METHOD(BoxBoundProbe)
    {
        const D3DXVECTOR3 lo(-1.0f, -1.0f, -1.0f), hi(1.0f, 2.0f, 1.0f);
        D3DXVECTOR3 o(-10.0f, 0.5f, 0.0f), d(3.0f, 0.0f, 0.0f);
        Assert::IsTrue(D3DXBoxBoundProbe(&lo, &hi, &o, &d) ? true : false, L"straight through");
        D3DXVECTOR3 d2(10.0f, 0.5f, 0.5f);
        Assert::IsTrue(D3DXBoxBoundProbe(&lo, &hi, &o, &d2) ? true : false, L"oblique");
        D3DXVECTOR3 d3(10.0f, 3.0f, 0.0f);
        Assert::IsFalse(D3DXBoxBoundProbe(&lo, &hi, &o, &d3) ? true : false, L"miss above");
        D3DXVECTOR3 back(-3.0f, 0.0f, 0.0f);
        Assert::IsFalse(D3DXBoxBoundProbe(&lo, &hi, &o, &back) ? true : false, L"behind");
        D3DXVECTOR3 inside(0.0f, 0.0f, 0.0f), any(0.3f, -0.7f, 0.2f);
        Assert::IsTrue(D3DXBoxBoundProbe(&lo, &hi, &inside, &any) ? true : false, L"from inside");
        D3DXVECTOR3 o2(5.0f, 5.0f, 0.0f), down(0.0f, -1.0f, 0.0f);
        Assert::IsFalse(D3DXBoxBoundProbe(&lo, &hi, &o2, &down) ? true : false, L"parallel, outside");
        D3DXVECTOR3 o3(0.5f, 5.0f, 0.0f);
        Assert::IsTrue(D3DXBoxBoundProbe(&lo, &hi, &o3, &down) ? true : false, L"parallel, inside");
        const D3DXVECTOR3 pt(2.0f, 2.0f, 2.0f);
        D3DXVECTOR3 o4(0.0f, 2.0f, 2.0f), dx(1.0f, 0.0f, 0.0f);
        Assert::IsFalse(D3DXBoxBoundProbe(&pt, &pt, &o4, &dx) ? true : false, L"a point box");
    }

    TEST_METHOD(ColorPacking)
    {
        D3DXCOLOR c((DWORD) 0x80FF4000);
        CheckNear(1.0, c.r, L"r");
        CheckNear(64.0 / 255.0, c.g, L"g");
        CheckNear(0.0, c.b, L"b");
        CheckNear(128.0 / 255.0, c.a, L"a");
        Assert::AreEqual((DWORD) 0x80FF4000, (DWORD) c);
        D3DXCOLOR d(1.5f, -0.25f, 0.5f, 0.999f);
        Assert::AreEqual((DWORD) 0xFFFF0080, (DWORD) d);
        D3DXCOLOR mid(0.5f, 0.2f, 0.0f, 1.0f);
        Assert::AreEqual((DWORD) 0xFF803300, (DWORD) mid);
        D3DXCOLOR e(0.0f, 0.0f, 0.0f, 0.997f);
        Assert::AreEqual((DWORD) 0xFE000000, (DWORD) e);
    }
};

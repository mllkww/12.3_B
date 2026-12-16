#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <cstdlib>
#include "Student.h"

using namespace std;

int input_int(const char* text, int min, int max)
{
    int x;
    cout << text;
    while (!(cin >> x) || x < min || x > max)
    {
        if (cin.eof())
            exit(0);
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Error input! " << text;
    }
    return x;
}

const char* spec_name(Spec spec)
{
    const char* specName[] = { "KN", "INF", "ME", "FI", "TN" };
    return specName[spec];
}

int get_third(const Student& s)
{
    switch (s.spec)
    {
    case KN:
        return s.third.prog;
    case IF:
        return s.third.num;
    default:
        return s.third.ped;
    }
}

// Variant 13: third mark, specialty, surname (ascending)
int compare(const Student& a, const Student& b)
{
    if (get_third(a) != get_third(b))
        return get_third(a) - get_third(b);

    // Alphabetical order of Ukrainian specialty names: IF, KN, ME, TN, FI
    const int order[] = { 1, 0, 2, 4, 3 };
    if (a.spec != b.spec)
        return order[a.spec] - order[b.spec];

    return strcmp(a.name, b.name);
}

int count(const char* fname)
{
    ifstream f(fname, ios::binary);
    if (!f)
        return -1;

    f.seekg(0, ios::end);
    if (!f)
        return -1;

    return (int)(f.tellg() / (streamoff)sizeof(Student));
}

Student f_read(fstream& f, int i)
{
    Student s = {};
    f.seekg(i * (streamoff)sizeof(Student));
    f.read((char*)&s, sizeof(Student));
    return s;
}

void f_write(fstream& f, int i, const Student& s)
{
    f.seekp(i * (streamoff)sizeof(Student));
    f.write((char*)&s, sizeof(Student));
}

void enter_save(char* fname)
{
    ofstream f(fname, ios::binary);
    if (!f)
    {
        cerr << "Error opening file '" << fname << "'" << endl;
        return;
    }

    Student s = {};
    char ch;
    do
    {
        cout << "name:    ";
        if (!(cin >> setw(sizeof(s.name)) >> s.name))
            return;
        s.course = input_int("course:  ", 1, 6);
        s.spec = (Spec)input_int("spec (0-KN, 1-INF, 2-ME, 3-FI, 4-TN): ", KN, TN);
        s.physics = input_int("physics: ", 2, 5);
        s.math = input_int("math:    ", 2, 5);

        switch (s.spec)
        {
        case KN:
            s.third.prog = input_int("programming: ", 2, 5);
            break;
        case IF:
            s.third.num = input_int("numerical methods: ", 2, 5);
            break;
        default:
            s.third.ped = input_int("pedagogy: ", 2, 5);
        }

        if (!f.write((char*)&s, sizeof(Student)))
        {
            cerr << "Error writing file." << endl;
            return;
        }

        do
        {
            cout << "Continue? (Y/N) ";
            if (!(cin >> ch))
                return;
        } while (ch != 'Y' && ch != 'y' && ch != 'N' && ch != 'n');
    } while (ch == 'Y' || ch == 'y');
}

static void print_line(char ch)
{
    for (int i = 0; i < 91; i++)
        cout << ch;
    cout << endl;
}

void print_header()
{
    cout << endl << "Students" << endl;
    print_line('=');
    cout << left
        << "| " << setw(4) << "N"
        << " | " << setw(15) << "Name"
        << " | " << setw(8) << "Course"
        << " | " << setw(6) << "Spec"
        << " | " << setw(6) << "Phys"
        << " | " << setw(6) << "Math"
        << " | " << setw(6) << "Prog"
        << " | " << setw(6) << "Num"
        << " | " << setw(6) << "Ped"
        << " |" << endl;
    print_line('-');
}

void print_student(int i, const Student& s)
{
    cout << left
        << "| " << setw(4) << i
        << " | " << setw(15) << s.name
        << " | " << setw(8) << s.course
        << " | " << setw(6) << spec_name(s.spec)
        << " | " << setw(6) << s.physics
        << " | " << setw(6) << s.math;

    switch (s.spec)
    {
    case KN:
        cout << " | " << setw(6) << s.third.prog
            << " | " << setw(6) << ""
            << " | " << setw(6) << "";
        break;
    case IF:
        cout << " | " << setw(6) << ""
            << " | " << setw(6) << s.third.num
            << " | " << setw(6) << "";
        break;
    default:
        cout << " | " << setw(6) << ""
            << " | " << setw(6) << ""
            << " | " << setw(6) << s.third.ped;
    }
    cout << " |" << endl;
}

void load_print(char* fname)
{
    ifstream f(fname, ios::binary);
    if (!f)
    {
        cerr << "Error opening file '" << fname << "'" << endl;
        return;
    }

    Student s;
    int i = 1;
    print_header();
    while (f.read((char*)&s, sizeof(Student)))
        print_student(i++, s);
    print_line('=');
}

void print_index(char* fname, char* iname)
{
    fstream f(fname, ios::binary | ios::in);
    ifstream g(iname, ios::binary);
    if (!f || !g)
    {
        cerr << "Error opening file." << endl;
        return;
    }

    int k;
    int i = 1;
    int n = count(fname);
    print_header();
    while (g.read((char*)&k, sizeof(int)))
    {
        if (k < 0 || k >= n)
        {
            cerr << "Incorrect index." << endl;
            return;
        }
        Student s = f_read(f, k);
        if (!f)
        {
            cerr << "Error reading file." << endl;
            return;
        }
        print_student(i++, s);
    }
    print_line('=');
}

// Physical sorting: bubble sort
bool phys_sort(char* fname)
{
    int n = count(fname);
    fstream f(fname, ios::binary | ios::in | ios::out);
    if (!f || n < 0)
        return false;

    for (int i0 = 1; i0 < n; i0++)
        for (int i1 = 0; i1 < n - i0; i1++)
        {
            Student a = f_read(f, i1);
            Student b = f_read(f, i1 + 1);
            if (!f)
                return false;

            if (compare(a, b) > 0)
            {
                f_write(f, i1, b);
                f_write(f, i1 + 1, a);
                if (!f)
                    return false;
            }
        }
    return true;
}

// Index sorting: bubble sort of the index file
bool index_sort(char* fname, char* iname)
{
    if (strcmp(fname, iname) == 0)
        return false;

    int n = count(fname);
    if (n < 0)
        return false;
    fstream f(fname, ios::binary | ios::in);
    if (!f)
        return false;

    ofstream out(iname, ios::binary);
    if (!out)
        return false;
    for (int i = 0; i < n; i++)
        out.write((char*)&i, sizeof(int));
    out.close();
    if (!out)
        return false;

    fstream g(iname, ios::binary | ios::in | ios::out);
    if (!g)
        return false;

    for (int i0 = 1; i0 < n; i0++)
        for (int i1 = 0; i1 < n - i0; i1++)
        {
            int a, b;
            g.seekg(i1 * (streamoff)sizeof(int));
            g.read((char*)&a, sizeof(int));
            g.read((char*)&b, sizeof(int));
            if (!g)
                return false;

            Student sa = f_read(f, a);
            Student sb = f_read(f, b);
            if (!f)
                return false;

            if (compare(sa, sb) > 0)
            {
                g.seekp(i1 * (streamoff)sizeof(int));
                g.write((char*)&b, sizeof(int));
                g.write((char*)&a, sizeof(int));
                if (!g)
                    return false;
            }
        }
    return true;
}

// Returns record number (from 0), -1 if absent, -2 on file error
int bin_search(char* fname, char* iname, const Student& key)
{
    fstream f(fname, ios::binary | ios::in);
    ifstream g(iname, ios::binary);
    int n = count(fname);
    if (!f || !g || n < 0)
        return -2;

    int left = 0;
    int right = n - 1;
    while (left <= right)
    {
        int mid = (left + right) / 2;
        int k;
        g.seekg(mid * (streamoff)sizeof(int));
        g.read((char*)&k, sizeof(int));
        if (!g || k < 0 || k >= n)
            return -2;

        Student s = f_read(f, k);
        if (!f)
            return -2;
        int r = compare(s, key);
        if (r == 0)
            return k;
        if (r < 0)
            left = mid + 1;
        else
            right = mid - 1;
    }
    return -1;
}
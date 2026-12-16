#pragma once

#include <fstream>

enum Spec { KN, IF, ME, FI, TN };

union Third
{
    int prog;
    int num;
    int ped;
};

struct Student
{
    char name[64];
    int course;
    Spec spec;
    int physics;
    int math;
    Third third;
};

int input_int(const char* text, int min, int max);
const char* spec_name(Spec spec);
int get_third(const Student& s);
int compare(const Student& a, const Student& b);
int count(const char* fname);

Student f_read(std::fstream& f, int i);
void f_write(std::fstream& f, int i, const Student& s);

void enter_save(char* fname);
void print_header();
void print_student(int i, const Student& s);
void load_print(char* fname);
void print_index(char* fname, char* iname);

bool phys_sort(char* fname);
bool index_sort(char* fname, char* iname);
int bin_search(char* fname, char* iname, const Student& key);
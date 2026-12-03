#pragma once

#include <iostream>

class String {
 public:
  String();
  String(const char* str);
  String(size_t n, char c);
  String(const String& other);
  String& operator=(const String& other);
  ~String();

  char& operator[](size_t index);
  const char& operator[](size_t index) const;

  size_t Length() const;
  size_t Size() const;
  size_t Capacity() const;

  void PushBack(char c);
  void PopBack();

  char& Front();
  const char& Front() const;
  char& Back();
  const char& Back() const;

  String& operator+=(const String& other);
  String& operator+=(char c);

  size_t Find(const String& substring) const;
  size_t Rfind(const String& substring) const;
  String Substr(size_t start, size_t count) const;

  bool Empty() const;
  void Clear();
  void ShrinkToFit();

  char* Data();
  const char* Data() const;

 private:
  void Reallocate(size_t new_capacity);
  char* data_;
  size_t size_;
  size_t capacity_;
};

bool operator<(const String& a, const String& b);
bool operator>(const String& a, const String& b);
bool operator<=(const String& a, const String& b);
bool operator>=(const String& a, const String& b);
bool operator==(const String& a, const String& b);
bool operator!=(const String& a, const String& b);

String operator+(const String& a, const String& b);
String operator+(const String& a, char c);
String operator+(char c, const String& b);

std::ostream& operator<<(std::ostream& out, const String& s);
std::istream& operator>>(std::istream& in, String& s);
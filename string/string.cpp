#include "../string.hpp"

#include <cstring>

String::String() : data_(new char[1]), size_(0), capacity_(0) {
  data_[0] = '\0';
}

String::String(const char* str)
    : data_(new char[strlen(str) + 1]), size_(strlen(str)), capacity_(size_) {
  memcpy(data_, str, size_ + 1);
}

String::String(size_t n, char c)
    : data_(new char[n + 1]), size_(n), capacity_(n) {
  memset(data_, c, n);
  data_[n] = '\0';
}

String::String(const String& other)
    : data_(new char[other.size_ + 1]),
      size_(other.size_),
      capacity_(other.size_) {
  memcpy(data_, other.data_, size_ + 1);
}

String& String::operator=(const String& other) {
  if (this == &other) {
    return *this;
  }
  if (capacity_ < other.size_) {
    char* new_data = new char[other.size_ + 1];
    delete[] data_;
    data_ = new_data;
    capacity_ = other.size_;
  }
  memcpy(data_, other.data_, other.size_ + 1);
  size_ = other.size_;
  return *this;
}

String::~String() {
  delete[] data_;
}

char& String::operator[](size_t index) {
  return data_[index];
}

const char& String::operator[](size_t index) const {
  return data_[index];
}

size_t String::Length() const {
  return size_;
}

size_t String::Size() const {
  return size_;
}

size_t String::Capacity() const {
  return capacity_;
}

void String::Reallocate(size_t new_capacity) {
  char* new_data = new char[new_capacity + 1];
  memcpy(new_data, data_, size_ + 1);
  delete[] data_;
  data_ = new_data;
  capacity_ = new_capacity;
}

void String::PushBack(char c) {
  if (size_ == capacity_) {
    Reallocate(capacity_ == 0 ? 1 : 2 * capacity_);
  }
  data_[size_] = c;
  size_++;
  data_[size_] = '\0';
}

void String::PopBack() {
  if (size_ == 0) {
    return;
  }
  size_--;
  data_[size_] = '\0';
}

char& String::Front() {
  return data_[0];
}

const char& String::Front() const {
  return data_[0];
}

char& String::Back() {
  return data_[size_ - 1];
}

const char& String::Back() const {
  return data_[size_ - 1];
}

String& String::operator+=(const String& other) {
  size_t new_size = size_ + other.size_;
  if (new_size > capacity_) {
    size_t new_capacity = 2 * capacity_;
    if (new_capacity < new_size) {
      new_capacity = new_size;
    }
    char* new_data = new char[new_capacity + 1];
    memcpy(new_data, data_, size_);
    memcpy(new_data + size_, other.data_, other.size_);
    delete[] data_;
    data_ = new_data;
    capacity_ = new_capacity;
  } else {
    memcpy(data_ + size_, other.data_, other.size_);
  }
  size_ = new_size;
  data_[size_] = '\0';
  return *this;
}

String& String::operator+=(char c) {
  PushBack(c);
  return *this;
}

size_t String::Find(const String& substring) const {
  if (substring.size_ == 0) return 0;
  if (substring.size_ > size_) return size_;
  for (size_t i = 0; i + substring.size_ <= size_; ++i) {
    if (memcmp(data_ + i, substring.data_, substring.size_) == 0) {
      return i;
    }
  }
  return size_;
}

size_t String::Rfind(const String& substring) const {
  if (substring.size_ == 0) return size_;
  if (substring.size_ > size_) return size_;
  for (size_t i = size_ - substring.size_ + 1; i > 0; i--) {
    if (memcmp(data_ + i - 1, substring.data_, substring.size_) == 0) {
      return i - 1;
    }
  }
  return size_;
}

String String::Substr(size_t start, size_t count) const {
  if (start > size_) {
    start = size_;
  }
  if (count > size_ - start) {
    count = size_ - start;
  }
  String result(count, '\0');
  memcpy(result.data_, data_ + start, count);
  return result;
}

bool String::Empty() const {
  return size_ == 0;
}

void String::Clear() {
  size_ = 0;
  data_[0] = '\0';
}

void String::ShrinkToFit() {
  if (capacity_ > size_) {
    Reallocate(size_);
  }
}

char* String::Data() {
  return data_;
}

const char* String::Data() const {
  return data_;
}

bool operator<(const String& a, const String& b) {
  size_t min_size = a.Size() < b.Size() ? a.Size() : b.Size();
  int result = memcmp(a.Data(), b.Data(), min_size);
  if (result != 0) {
    return result < 0;
  }
  return a.Size() < b.Size();
}

bool operator>(const String& a, const String& b) {
  return b < a;
}

bool operator<=(const String& a, const String& b) {
  return !(b < a);
}

bool operator>=(const String& a, const String& b) {
  return !(a < b);
}

bool operator==(const String& a, const String& b) {
  return a.Size() == b.Size() && memcmp(a.Data(), b.Data(), a.Size()) == 0;
}

bool operator!=(const String& a, const String& b) {
  return !(a == b);
}

String operator+(const String& a, const String& b) {
  String result(a.Size() + b.Size(), '\0');
  memcpy(result.Data(), a.Data(), a.Size());
  memcpy(result.Data() + a.Size(), b.Data(), b.Size());
  return result;
}

String operator+(const String& a, char c) {
  String result(a.Size() + 1, c);
  memcpy(result.Data(), a.Data(), a.Size());
  return result;
}

String operator+(char c, const String& b) {
  String result(b.Size() + 1, c);
  memcpy(result.Data() + 1, b.Data(), b.Size());
  return result;
}

std::ostream& operator<<(std::ostream& out, const String& s) {
  out.write(s.Data(), s.Size());
  return out;
}

static bool IsSpace(int ch) {
  return ch == ' ' || (ch >= '\t' && ch <= '\r');
}

std::istream& operator>>(std::istream& in, String& s) {
  s.Clear();
  char c;
  if (!(in >> c)) {
    return in;
  }
  s.PushBack(c);
  while (true) {
    int next = in.peek();
    if (next == std::istream::traits_type::eof() || IsSpace(next)) {
      break;
    }
    in.get(c);
    s.PushBack(c);
  }
  return in;
}
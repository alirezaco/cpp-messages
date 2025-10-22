#ifndef SINGLETON_HPP
#define SINGLETON_HPP

#pragma once

#include <memory>
#include <mutex>

template <typename T>
class SingletonBase
{
public:
  // جلوگیری از کپی و جابجایی
  SingletonBase(const SingletonBase &) = delete;
  SingletonBase &operator=(const SingletonBase &) = delete;
  SingletonBase(SingletonBase &&) = delete;
  SingletonBase &operator=(SingletonBase &&) = delete;

  static T *Instance()
  {
    std::call_once(initFlag, []()
                   { instance = std::make_unique<T>(); });
    return instance.get();
  }

protected:
  SingletonBase() = default;
  virtual ~SingletonBase() = default;

private:
  static std::unique_ptr<T> instance;
  static std::once_flag initFlag;
};

// تعریف متغیرهای static
template <typename T>
std::unique_ptr<T> SingletonBase<T>::instance = nullptr;

template <typename T>
std::once_flag SingletonBase<T>::initFlag;

#endif // SINGLETON_HPP
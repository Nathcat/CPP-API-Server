#ifndef _NATHCAT_LOGGING
#define _NATHCAT_LOGGING

#include <iostream>
#include <ostream>
#include <string>
#include <thread>
namespace nathcat {
namespace logging {
class Logger {
public:
  const std::string name;

  inline Logger(std::string name) : name(name) {};

  inline void operator<<(std::string msg) {
    std::cout << name << " - (" << std::this_thread::get_id() << ") $ " << msg
              << std::endl;
  }
};
} // namespace logging
} // namespace nathcat

#endif

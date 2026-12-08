#ifndef LORD_SUMI_APPOINTMENT_CORE_HPP
#define LORD_SUMI_APPOINTMENT_CORE_HPP
#include <stddef.h>
#include <stdint.h>
namespace appointments {
struct Slot { uint16_t start_minute,end_minute; };
enum class Status { Ok, Invalid, Full, Conflict, NotFound };
template <size_t Capacity> class Calendar {
 public:
  Calendar():count_(0){}
  Status book(uint16_t start,uint16_t end) {
    if(start>=end || end>1440) return Status::Invalid;
    for(size_t i=0;i<count_;++i)
      if(start<slots_[i].end_minute && slots_[i].start_minute<end)
        return Status::Conflict;
    if(count_>=Capacity) return Status::Full;
    slots_[count_++] = Slot{start,end};
    return Status::Ok;
  }
  Status cancel(uint16_t start,uint16_t end) {
    for(size_t i=0;i<count_;++i) if(slots_[i].start_minute==start && slots_[i].end_minute==end) {
      for(size_t j=i+1;j<count_;++j) slots_[j-1]=slots_[j];
      --count_; return Status::Ok;
    }
    return Status::NotFound;
  }
  size_t size() const { return count_; }
  bool available(uint16_t start,uint16_t end) const {
    if(start>=end || end>1440) return false;
    for(size_t i=0;i<count_;++i)
      if(start<slots_[i].end_minute && slots_[i].start_minute<end) return false;
    return true;
  }
 private:
  Slot slots_[Capacity ? Capacity : 1]; size_t count_;
};
}
#endif

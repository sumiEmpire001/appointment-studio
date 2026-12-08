#include <cassert>
#include "appointment_core.hpp"
int main() {
  appointments::Calendar<2> c;
  using appointments::Status;
  assert(c.book(540,570)==Status::Ok);
  assert(c.book(570,600)==Status::Ok);
  assert(c.book(560,580)==Status::Conflict);
  assert(c.book(600,630)==Status::Full);
  assert(!c.available(550,560));
  assert(c.available(600,630));
  assert(c.book(900,900)==Status::Invalid);
  assert(c.book(1430,1450)==Status::Invalid);
  assert(c.cancel(540,570)==Status::Ok);
  assert(c.cancel(540,570)==Status::NotFound);
  assert(c.book(600,630)==Status::Ok);
  assert(c.size()==2);
}

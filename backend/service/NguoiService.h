#ifndef SERVICE_NGUOI_H
#define SERVICE_NGUOI_H

#include "backend/repository/NguoiRepository.h"

class NguoiService {
private:
    NguoiRepository& repo;
public:
    explicit NguoiService(NguoiRepository& r) : repo(r) {}
    NguoiRepository& repository() { return repo; }
};

#endif // SERVICE_NGUOI_H
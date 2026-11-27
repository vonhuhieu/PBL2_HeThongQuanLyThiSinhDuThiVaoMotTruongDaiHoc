#ifndef SERVICE_KHOA_HOC_H
#define SERVICE_KHOA_HOC_H

#include "backend/repository/KhoaHocRepository.h"

class KhoaHocService {
private:
    KhoaHocRepository& repo;
public:
    explicit KhoaHocService(KhoaHocRepository& r) : repo(r) {}
    KhoaHocRepository& repository() { return repo; }
};

#endif // SERVICE_KHOA_HOC_H
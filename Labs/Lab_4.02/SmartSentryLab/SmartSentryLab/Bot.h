#pragma once
#include <memory>

class Bot
{
public:
    explicit Bot(int t_id);
    ~Bot();

    int id() const;
    void setPartner(std::weak_ptr<Bot> t_partner);
    int partnerId() const;

private:
    int m_id;
    std::weak_ptr<Bot> m_partner;
};

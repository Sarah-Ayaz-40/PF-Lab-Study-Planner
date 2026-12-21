#ifndef PET_H
#define PET_H

#include <QObject>

class pet : public QObject
{
    Q_OBJECT
public:
    explicit pet(QObject *parent = nullptr);

signals:
};

#endif // PET_H

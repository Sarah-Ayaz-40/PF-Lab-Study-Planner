#ifndef TASK_H
#define TASK_H

#endif // TASK_H
#pragma once
#include <QString>
#include <QDate>

enum class Priority { Low, Medium, High };

struct Task {
    QString title;
    Priority priority;
    QDate dueDate;
    bool completed = false;
    QDate lastPenaltyDate;
};
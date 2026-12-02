#pragma once

#include "Post.h"

#include <QByteArray>
#include <QVector>

#include <variant>

namespace PostJson
{
std::variant<QVector<Post>, QString> decode(const QByteArray &json);
QByteArray encode(const QVector<Post> &posts);
}

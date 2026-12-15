#include <algorithm>

#include "launcher-flow-model.hpp"

void LauncherFlowModel::setSourceModel(QAbstractItemModel *source) {
  setFilterRole(source ? source->roleNames().key(QByteArrayLiteral("isSelectable"), -1) : -1);
  QSortFilterProxyModel::setSourceModel(source);
}

bool LauncherFlowModel::filterAcceptsRow(int row, const QModelIndex &parent) const {
  return filterRole() < 0 || sourceModel()->index(row, 0, parent).data(filterRole()).toBool();
}

int LauncherFlowModel::sourceRow(int resultRow) const { return mapToSource(index(resultRow, 0)).row(); }

int LauncherFlowModel::resultRow(int sourceRow) const {
  return sourceModel() ? mapFromSource(sourceModel()->index(sourceRow, 0)).row() : -1;
}

int LauncherFlowModel::neighbor(int row, int horizontal, int vertical, int columns) const {
  const int count = rowCount();
  if (count == 0 || columns <= 0) return -1;
  if (row < 0 || row >= count) return 0;

  const int targetColumn = row % columns + horizontal;
  const int targetRow = row / columns + vertical;
  if (targetColumn < 0 || targetColumn >= columns || targetRow < 0 || targetRow > (count - 1) / columns)
    return row;
  return std::min(targetRow * columns + targetColumn, count - 1);
}

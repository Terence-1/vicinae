#pragma once
#include <QSortFilterProxyModel>
#include <QtQml/qqmlregistration.h>

class LauncherFlowModel : public QSortFilterProxyModel {
  Q_OBJECT
  QML_ELEMENT

public:
  Q_INVOKABLE int sourceRow(int resultRow) const;
  Q_INVOKABLE int resultRow(int sourceRow) const;
  Q_INVOKABLE int neighbor(int row, int horizontal, int vertical, int columns) const;

  using QSortFilterProxyModel::QSortFilterProxyModel;
  void setSourceModel(QAbstractItemModel *source) override;

protected:
  bool filterAcceptsRow(int row, const QModelIndex &parent) const override;
};

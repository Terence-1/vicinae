#include <QColor>
#include <QDir>
#include <QFile>
#include <QJSEngine>
#include <QPointer>
#include <QSaveFile>
#include <QSignalSpy>
#include <QStandardItemModel>
#include <QTemporaryDir>
#include <QTest>

#include "launcher-theme-loader.hpp"
#include "launcher-theme-geometry.hpp"
#include "launcher-theme-style.hpp"
#include "launcher-theme.hpp"
#include "launcher-visual-slot.hpp"
#include "ui/views/launcher-flow-model.hpp"

namespace {
constexpr auto THEME = R"(
import QtQuick
import QtQuick.Layouts
import Vicinae.Ui

LauncherTheme {
    apiVersion: 2
    layout: ColumnLayout {
        LauncherRegion { role: LauncherRegion.Search }
        Item {
            LauncherRegion { role: LauncherRegion.Results }
        }
    }
}
)";

bool writeTheme(const QString &path, const QByteArray &source) {
  QSaveFile file(path);
  return file.open(QIODevice::WriteOnly) && file.write(source) == source.size() && file.commit();
}
} // namespace

class LauncherThemeTest : public QObject {
  Q_OBJECT

private slots:
  void resolvesThemeGeometryAgainstWorkArea() {
    const QVariantMap geometry{{QStringLiteral("width"), QStringLiteral("70%")},
                               {QStringLiteral("height"), QStringLiteral("content")},
                               {QStringLiteral("maxWidth"), 700},
                               {QStringLiteral("minHeight"), 48},
                               {QStringLiteral("anchor"), QStringLiteral("bottom-right")},
                               {QStringLiteral("offsetX"), -12},
                               {QStringLiteral("offsetY"), -8}};
    const auto validated = validateLauncherStyle({{QStringLiteral("geometry"), geometry}});
    QVERIFY(validated);
    const auto options = validated->value(QStringLiteral("geometry")).toMap();
    QCOMPARE(launcherThemeGeometry::dimension(options, true, 770, 1200, 0), 700);
    QCOMPARE(launcherThemeGeometry::dimension(options, true, 770, 800, 0), 560);
    QCOMPARE(launcherThemeGeometry::dimension(options, false, 480, 720, 39), 48);
    QCOMPARE(launcherThemeGeometry::dimension(options, false, 480, 720, 80), 80);
    QCOMPARE(launcherThemeGeometry::dimension(options, false, 480, 720, 0), 480);
    QCOMPARE(launcherThemeGeometry::position(options, QRect(100, 50, 1200, 720), QSize(700, 48), {}),
             QPoint(588, 714));

    auto invalid = geometry;
    invalid.insert(QStringLiteral("minWidth"), 900);
    QVERIFY(!validateLauncherStyle({{QStringLiteral("geometry"), invalid}}));
    invalid = geometry;
    invalid.insert(QStringLiteral("width"), QStringLiteral("110%"));
    QVERIFY(!validateLauncherStyle({{QStringLiteral("geometry"), invalid}}));
  }

  void loadsNamedThemesAndReportsFileLocations() {
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const auto themeDir = directory.filePath(QStringLiteral("themes/example"));
    QVERIFY(QDir().mkpath(themeDir));
    const auto path = QDir(themeDir).filePath(QStringLiteral("launcher.qml"));
    QVERIFY(writeTheme(path, THEME));
    const auto metadata = QDir(themeDir).filePath(QStringLiteral("metadata.json"));
    QVERIFY(writeTheme(metadata, R"({"name":"Example theme","description":"Recorded metadata"})"));

    LauncherThemeLoader loader(directory.path());
    const auto entries = loader.entries();
    const auto example = entries.last().toMap();
    QCOMPARE(example.value(QStringLiteral("id")).toString(), QStringLiteral("user:example"));
    QCOMPARE(example.value(QStringLiteral("displayName")).toString(), QStringLiteral("Example theme"));
    for (const auto &value : entries) {
      const auto entry = value.toMap();
      const auto id = entry.value(QStringLiteral("id")).toString();
      if (!id.startsWith(u"builtin:")) continue;
      QVERIFY(!entry.value(QStringLiteral("preview")).toUrl().isEmpty());
      loader.select(true, id);
      QVERIFY2(loader.theme(), qPrintable(loader.diagnostic()));
    }
    QCOMPARE(entries.size(), 7);

    loader.select(true, QStringLiteral("user:example"));
    const auto *valid = loader.theme();
    QVERIFY(valid);
    QVERIFY(writeTheme(path, "import Vicinae.Ui\nLauncherTheme {\n    apiVersion: ;\n}\n"));
    loader.reload();
    QCOMPARE(loader.theme(), valid);
    QVERIFY(loader.diagnostic().contains(QStringLiteral("launcher.qml:3")));
    loader.select(false, QStringLiteral("local"));
    QVERIFY(!loader.theme());
    QVERIFY(loader.diagnostic().isEmpty());
  }

  void mapsFlowRowsAndTraversesGrid() {
    constexpr int SELECTABLE_ROLE = Qt::UserRole + 1;
    QStandardItemModel source(7, 1);
    source.setItemRoleNames({{SELECTABLE_ROLE, QByteArrayLiteral("isSelectable")}});
    for (int row = 0; row < source.rowCount(); ++row)
      source.setData(source.index(row, 0), row != 0 && row != 4, SELECTABLE_ROLE);
    LauncherFlowModel flow;
    flow.setSourceModel(&source);
    QCOMPARE(flow.rowCount(), 5);
    QCOMPARE(flow.sourceRow(0), 1);
    QCOMPARE(flow.sourceRow(3), 5);
    QCOMPARE(flow.resultRow(4), -1);
    QCOMPARE(flow.resultRow(6), 4);
    QCOMPARE(flow.neighbor(-1, 1, 0, 3), 0);
    QCOMPARE(flow.neighbor(2, 1, 0, 3), 2);
    QCOMPARE(flow.neighbor(1, 0, 1, 3), 4);
    QCOMPARE(flow.neighbor(2, 0, 1, 3), 4);
    QCOMPARE(flow.neighbor(4, 0, -1, 3), 1);
    QCOMPARE(flow.neighbor(3, -1, 0, 5), 2);
  }

  void exposesRegions() {
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const auto path = directory.filePath(QStringLiteral("launcher.qml"));
    QVERIFY(writeTheme(path, THEME));

    LauncherThemeLoader loader(directory.path());
    QVERIFY(!loader.theme());
    loader.setEnabled(true);
    const auto *theme = loader.theme();
    QVERIFY(theme);
    QVERIFY(theme->layoutItem());
    QVERIFY(theme->searchRegion());
    QVERIFY(theme->resultsRegion());
    QVERIFY(!theme->footerRegion());
  }

  void rejectsInvalidThemes_data() {
    QTest::addColumn<QByteArray>("source");
    QTest::newRow("wrong version") << QByteArray(THEME).replace("apiVersion: 2", "apiVersion: 1");
    QTest::newRow("wrong root") << QByteArray("import QtQuick; Item {}");
    QTest::newRow("wrong layout type") << QByteArray(
        "import QtQuick; import Vicinae.Ui; LauncherTheme { apiVersion: 2; layout: QtObject {} }");
    QTest::newRow("missing search") << QByteArray(THEME).replace("role: LauncherRegion.Search",
                                                                 "role: LauncherRegion.Footer");
    QTest::newRow("duplicate search")
        << QByteArray(THEME).replace("role: LauncherRegion.Results", "role: LauncherRegion.Search");
    QTest::newRow("unknown role") << QByteArray(THEME).replace("role: LauncherRegion.Search",
                                                               "role: LauncherRegion.Unassigned");
  }

  void rejectsInvalidThemes() {
    QFETCH(QByteArray, source);
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    QVERIFY(writeTheme(directory.filePath(QStringLiteral("launcher.qml")), source));
    LauncherThemeLoader loader(directory.path());
    loader.setEnabled(true);
    QVERIFY(!loader.theme());
  }

  void appliesStandaloneStyle() {
    constexpr auto STYLED = R"(
import QtQuick
import Vicinae.Ui

LauncherTheme {
    apiVersion: 2
    style: ({
        palette: { background: "#21182c" },
        typography: { family: "Inter", pointSize: 11.5 },
        window: { borderWidth: 0 },
        popup: { borderWidth: 2, borderColor: Qt.rgba(1, 0.5, 0, 1) }
    })
    background: Rectangle { color: "#221133" }
}
)";
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const auto path = directory.filePath(QStringLiteral("launcher.qml"));
    QVERIFY(writeTheme(path, STYLED));
    LauncherThemeLoader loader(directory.path());
    loader.setEnabled(true);
    const auto *theme = loader.theme();
    QVERIFY(theme);
    QVERIFY(!theme->layoutItem());
    QVERIFY(theme->backgroundItem());
    const auto styles = theme->styleValues();
    const auto window = styles.value(QStringLiteral("window")).toMap();
    const auto popup = styles.value(QStringLiteral("popup")).toMap();
    QCOMPARE(window.value(QStringLiteral("borderWidth")).toInt(), 0);
    QCOMPARE(popup.value(QStringLiteral("borderWidth")).toInt(), 2);
    QCOMPARE(popup.value(QStringLiteral("borderColor")).value<QColor>(), QColor::fromRgbF(1, 0.5, 0));
    const auto palette = styles.value(QStringLiteral("palette")).toMap();
    QCOMPARE(palette.value(QStringLiteral("background")).value<QColor>(), QColor(QStringLiteral("#21182c")));

    const QByteArray invalid = QByteArray(STYLED).replace("borderWidth: 2", "borderWidth: -3");
    QVERIFY(writeTheme(path, invalid));
    QTest::qWait(500);
    QCOMPARE(loader.theme(), theme);
  }

  void validatesVisualSlotsBeforeReload() {
    constexpr auto VISUALS = R"(
import QtQuick
import Vicinae.Ui

LauncherTheme {
    apiVersion: 2
    resultContent: LauncherVisual {
        id: row
        Text { text: row.presentation.title }
        ResultIcon { visible: row.presentation.hasIcon }
    }
    sectionContent: LauncherVisual {}
    emptyContent: LauncherVisual {}
    loadingContent: LauncherVisual {}
    gridOverlay: LauncherVisual {}
    formLabel: LauncherVisual {}
    detailBackground: LauncherVisual {}
    previewBackground: LauncherVisual {}
}
)";
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const auto path = directory.filePath(QStringLiteral("launcher.qml"));
    QVERIFY(writeTheme(path, VISUALS));
    LauncherThemeLoader loader(directory.path());
    loader.setEnabled(true);
    const auto *theme = loader.theme();
    QVERIFY(theme);
    QCOMPARE(theme->visuals().size(), 8);

    QJSEngine host;
    LauncherVisualSlot slot;
    slot.setSize(QSizeF(500, 38));
    const auto tokens = host.evaluate(QStringLiteral("[{text: 'Ctrl'}, {text: 'B'}]"));
    slot.setPresentation({
        {QStringLiteral("title"), QStringLiteral("Search Files")},
        {QStringLiteral("hasIcon"), true},
        {QStringLiteral("shortcutTokens"), QVariant::fromValue(tokens)},
    });
    const auto list = slot.presentation().value(QStringLiteral("shortcutTokens")).toList();
    QCOMPARE(list.size(), 2);
    QCOMPARE(list.front().toMap().value(QStringLiteral("text")).toString(), QStringLiteral("Ctrl"));
    slot.setComponent(theme->visuals().value(QStringLiteral("resultContent")).value<QQmlComponent *>());
    QVERIFY(slot.loaded());
    QVERIFY(slot.iconSlot());

    QVERIFY(
        writeTheme(path, QByteArray(VISUALS).replace("emptyContent: LauncherVisual", "emptyContent: Item")));
    QTest::qWait(500);
    QCOMPARE(loader.theme(), theme);
  }

  void reloadsWithoutLosingTheLastGoodTheme() {
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const auto path = directory.filePath(QStringLiteral("launcher.qml"));
    LauncherThemeLoader loader(directory.path());
    QSignalSpy changed(&loader, &LauncherThemeLoader::changed);
    loader.setEnabled(true);
    QVERIFY(!loader.theme());

    QVERIFY(writeTheme(path, THEME));
    QTRY_COMPARE(changed.size(), 1);
    QPointer first = loader.theme();
    QVERIFY(first);

    const auto invalid =
        QByteArray(THEME).replace("role: LauncherRegion.Results", "role: LauncherRegion.Search");
    QVERIFY(writeTheme(path, invalid));
    QTest::qWait(500);
    QCOMPARE(changed.size(), 1);
    QCOMPARE(loader.theme(), first);

    const auto withFooter = QByteArray(THEME).replace(
        "layout: ColumnLayout {", "layout: ColumnLayout { LauncherRegion { role: LauncherRegion.Footer }");
    QVERIFY(writeTheme(path, withFooter));
    QTRY_COMPARE(changed.size(), 2);
    QVERIFY(loader.theme());
    QVERIFY(loader.theme()->footerRegion());
    QTRY_VERIFY(first.isNull());

    QVERIFY(QFile::remove(path));
    QTRY_COMPARE(changed.size(), 3);
    QVERIFY(!loader.theme());
    QVERIFY(writeTheme(path, THEME));
    QTRY_COMPARE(changed.size(), 4);
    loader.setEnabled(false);
    QCOMPARE(changed.size(), 5);
    QVERIFY(!loader.theme());
  }
};

QTEST_MAIN(LauncherThemeTest)
#include "launcher-theme.moc"

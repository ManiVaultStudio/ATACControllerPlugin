#include "SettingsAction.h"
#include "QtTooltipKit.h"

#include <iostream>
#include <set>
#include "ATACControllerViewPlugin.h"
#include <string>
#include <QFileDialog>
#include <QPageLayout>
#include <QWebEngineView>
#include <chrono>
#include <typeinfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QStringList>
#include <QSet>
#include <QJsonValue>
using namespace mv;
using namespace mv::gui;

SettingsAction::SettingsAction(ATACControllerViewPlugin& ATACControllerViewPlugin) :
    WidgetAction(&ATACControllerViewPlugin, "ATACControllerViewPlugin"),
    _viewerPlugin(ATACControllerViewPlugin),
    _chartOptionsHolder(*this),
    _computationOptionsHolder(*this),
    _dataOptionsHolder(*this)
{
    setSerializationName("ATACControllerViewPlugin:Settings");
    _dataOptionsHolder.getPointDatasetAction().setSerializationName("ATACController:PointDataset");
    _dataOptionsHolder.getClusterDatasetAction().setSerializationName("ATACController:ClusterDataset");
    _computationOptionsHolder.getDimensionPickerAction().setSerializationName("ATACController:DimensionPicker");

    _dataOptionsHolder.getPointDatasetAction().setIconByName("database");
    qttooltipkit::set(_dataOptionsHolder.getPointDatasetAction(), tr("Point dataset"),
        tr("Select the points whose signal values will be summarized."));
    _dataOptionsHolder.getClusterDatasetAction().setIconByName("layer-group");
    qttooltipkit::set(_dataOptionsHolder.getClusterDatasetAction(), tr("Cluster dataset"),
        tr("Select cluster labels used to group the point values in the chart."));
    _computationOptionsHolder.getDimensionPickerAction().setIconByName("sliders");
    qttooltipkit::set(_computationOptionsHolder.getDimensionPickerAction(), tr("Point dimension"),
        tr("Choose the numeric point dimension used to calculate the chart values."));

    _dataOptionsHolder.getPointDatasetAction().setFilterFunction([this](mv::Dataset<DatasetImpl> dataset) -> bool {
        return dataset->getDataType() == PointType;
        });
    _dataOptionsHolder.getClusterDatasetAction().setFilterFunction([this](mv::Dataset<DatasetImpl> dataset) -> bool {
        return dataset->getDataType() ==ClusterType;
        });

    _dataOptionsHolder.getPointDatasetAction().setDefaultWidgetFlags(OptionAction::ComboBox);
    _dataOptionsHolder.getClusterDatasetAction().setDefaultWidgetFlags(OptionAction::ComboBox);
    _computationOptionsHolder.getDimensionPickerAction().setDefaultWidgetFlags(OptionAction::ComboBox);

    //chart customization options


    _chartOptionsHolder.getLegendFontsizeAction().setSerializationName("ATACController:ChartCustomization:Legend Font Size");
    _chartOptionsHolder.getLegendFontsizeAction().setToolTip("Legend Font Size");
    qttooltipkit::set(_chartOptionsHolder.getLegendFontsizeAction(), tr("Legend font size"),
        tr("Adjust the text size used for chart legend entries."));
    _chartOptionsHolder.getLegendFontsizeAction().setDefaultWidgetFlags(IntegralAction::Slider);
    _chartOptionsHolder.getLegendFontsizeAction().setRange(6, 36);
    _chartOptionsHolder.getLegendFontsizeAction().setValue(12);

    //"dense",
    //"dashed",
    //"crossed",
    //"horizontal",
    //"vertical",
    //"no brush"});

    _chartOptionsHolder.getRoundedBarsAction().setSerializationName("ATACController:ChartCustomization:Rounded Bars");
    _chartOptionsHolder.getRoundedBarsAction().setToolTip("Rounded Bars");
    qttooltipkit::set(_chartOptionsHolder.getRoundedBarsAction(), tr("Rounded bars"),
        tr("Use rounded corners on the chart bars."));
    _chartOptionsHolder.getRoundedBarsAction().setDefaultWidgetFlags(ToggleAction::CheckBox);
    _chartOptionsHolder.getRoundedBarsAction().setChecked(true);

    _chartOptionsHolder.getStackdirectionAction().setSerializationName("ATACController:ChartCustomization:Stack Direction");
    _chartOptionsHolder.getStackdirectionAction().setToolTip("Stack Direction");
    qttooltipkit::set(_chartOptionsHolder.getStackdirectionAction(), tr("Stack direction"),
        tr("Choose whether categories are stacked vertically or horizontally."));
    _chartOptionsHolder.getStackdirectionAction().setDefaultWidgetFlags(OptionAction::ComboBox);
    _chartOptionsHolder.getStackdirectionAction().setOptions({ "vertical","horizontal" });
    _chartOptionsHolder.getStackdirectionAction().setCurrentText("vertical");


    _chartOptionsHolder.getBarWidthAction().setSerializationName("ATACController:ChartCustomization:Bar Width");
    _chartOptionsHolder.getBarWidthAction().setToolTip("Bar Width");
    qttooltipkit::set(_chartOptionsHolder.getBarWidthAction(), tr("Bar width"),
        tr("Set the width of each bar relative to the available chart space."));
    _chartOptionsHolder.getBarWidthAction().setDefaultWidgetFlags(IntegralAction::Slider);
    _chartOptionsHolder.getBarWidthAction().setRange(1, 100);
    _chartOptionsHolder.getBarWidthAction().setValue(40);



    _chartOptionsHolder.getBarCornerRadiusAction().setSerializationName("ATACController:ChartCustomization:Bar Corner Radius");
    _chartOptionsHolder.getBarCornerRadiusAction().setToolTip("Bar Corner Radius");
    qttooltipkit::set(_chartOptionsHolder.getBarCornerRadiusAction(), tr("Bar corner radius"),
        tr("Adjust how rounded the corners of each bar appear."));
    _chartOptionsHolder.getBarCornerRadiusAction().setDefaultWidgetFlags(IntegralAction::Slider);
    _chartOptionsHolder.getBarCornerRadiusAction().setRange(0, 20);
    _chartOptionsHolder.getBarCornerRadiusAction().setValue(5);


    _chartOptionsHolder.getShowValuesOnSegmentsAction().setSerializationName("ATACController:ChartCustomization:Show Values On Segments");
    _chartOptionsHolder.getShowValuesOnSegmentsAction().setToolTip("Show Values On Segments");
    qttooltipkit::set(_chartOptionsHolder.getShowValuesOnSegmentsAction(), tr("Show values"),
        tr("Display the values on the bar segments."));
    _chartOptionsHolder.getShowValuesOnSegmentsAction().setDefaultWidgetFlags(ToggleAction::CheckBox);
    _chartOptionsHolder.getShowValuesOnSegmentsAction().setChecked(true);

    _chartOptionsHolder.getShowAxesAction().setSerializationName("ATACController:ChartCustomization:Show Axes");
    _chartOptionsHolder.getShowAxesAction().setToolTip("Show Axes");
    qttooltipkit::set(_chartOptionsHolder.getShowAxesAction(), tr("Show axes"),
        tr("Show or hide the chart axes and their labels."));
    _chartOptionsHolder.getShowAxesAction().setDefaultWidgetFlags(ToggleAction::CheckBox);
    _chartOptionsHolder.getShowAxesAction().setChecked(true);

    _chartOptionsHolder.getAxesFontsizeAction().setSerializationName("ATACController:ChartCustomization:Axes Font Size");
    _chartOptionsHolder.getAxesFontsizeAction().setToolTip("Axes Font Size");
    qttooltipkit::set(_chartOptionsHolder.getAxesFontsizeAction(), tr("Axes font size"),
        tr("Adjust the text size used for axis labels and tick values."));
    _chartOptionsHolder.getAxesFontsizeAction().setDefaultWidgetFlags(IntegralAction::Slider);
    _chartOptionsHolder.getAxesFontsizeAction().setRange(6, 36);
    _chartOptionsHolder.getAxesFontsizeAction().setValue(12);

    _chartOptionsHolder.getShowGridAction().setSerializationName("ATACController:ChartCustomization:Show Grid");
    _chartOptionsHolder.getShowGridAction().setToolTip("Show Grid");
    qttooltipkit::set(_chartOptionsHolder.getShowGridAction(), tr("Show grid"),
        tr("Show or hide chart grid lines."));
    _chartOptionsHolder.getShowGridAction().setDefaultWidgetFlags(ToggleAction::CheckBox);
    _chartOptionsHolder.getShowGridAction().setChecked(true);



    _chartOptionsHolder.getHighlightColorAction().setSerializationName("ATACController:ChartCustomization:Highlight Color");
    _chartOptionsHolder.getHighlightColorAction().setToolTip("Highlight Color");
    qttooltipkit::set(_chartOptionsHolder.getHighlightColorAction(), tr("Highlight color"),
        tr("Choose the color used to highlight selected chart elements."));
    _chartOptionsHolder.getHighlightColorAction().setDefaultWidgetFlags(ColorAction::Basic);
    _chartOptionsHolder.getHighlightColorAction().setColor(Qt::blue);

}

inline SettingsAction::ComputationOptionsHolder::ComputationOptionsHolder(SettingsAction& settingsAction) :
    HorizontalGroupAction(&settingsAction, "Computation Options"),
    _settingsOptions(settingsAction),
    _dimensionPickerAction(this, "Dimension")
{
    setText("Computation Options");
    setIcon(mv::util::StyledIcon("database"));
    setPopupSizeHint(QSize(300, 0));
    setConfigurationFlag(WidgetAction::ConfigurationFlag::Default);
    addAction(&_dimensionPickerAction);
}

inline SettingsAction::DataOptionsHolder::DataOptionsHolder(SettingsAction& settingsAction) :
    VerticalGroupAction(&settingsAction, "Data Options"),
    _settingsOptions(settingsAction),
    _pointDatasetAction(this, "Point dataset"),
    _clusterDatasetAction(this, "Cluster dataset")
{
    setText("Data Options");
    setIcon(mv::util::StyledIcon("database"));
    setPopupSizeHint(QSize(300, 0));
    setConfigurationFlag(WidgetAction::ConfigurationFlag::Default);
    addAction(&_pointDatasetAction);
    addAction(&_clusterDatasetAction);
}

inline SettingsAction::ChartOptionsHolder::ChartOptionsHolder(SettingsAction& settingsAction) :
    VerticalGroupAction(&settingsAction, "Chart Options"),
    _settingsOptions(settingsAction),
    //_clearChartDataAction(this, "Clear Chart Data"),
    //_showLegendAction(this, "Show Legend"),
    //_legendPositionAction(this, "Legend Position"),
    _legendFontsizeAction(this, "Legend Font Size"),
    //_legendStyleAction(this, "Legend Style"),
    _roundedBarsAction(this, "Rounded Bars"),
    _stackdirectionAction(this, "Stack Direction"),
    //_barSpacingAction(this, "Bar Spacing"),
    _barWidthAction(this, "Bar Width"),
    //_barBorderColorAction(this, "Bar Border Color"),
    //_barBorderThicknessAction(this, "Bar Border Thickness"),
    _barCornerRadiusAction(this, "Bar Corner Radius"),
    //_barOpacityAction(this, "Bar Opacity"),
    _showValuesOnSegmentsAction(this, "Show Values On Segments"),
    _showAxesAction(this, "Show Axes"),
    _axesFontsizeAction(this, "Axes Font Size"),
    _showGridAction(this, "Show Grid"),
    //_gridColorAction(this, "Grid Color"),
    _highlightColorAction(this, "Highlight Color")
    //_animationDurationAction(this, "Animation Duration")
{
    setText("Chart Options");
    setIcon(mv::util::StyledIcon("database"));
    setPopupSizeHint(QSize(300, 0));
    setConfigurationFlag(WidgetAction::ConfigurationFlag::Default);
    addAction(&_legendFontsizeAction);
    addAction(&_roundedBarsAction);
    addAction(&_stackdirectionAction);
    addAction(&_barWidthAction);
    addAction(&_barCornerRadiusAction);
    addAction(&_showValuesOnSegmentsAction);
    addAction(&_showAxesAction);
    addAction(&_axesFontsizeAction);
    addAction(&_showGridAction);
    addAction(&_highlightColorAction);
}

void SettingsAction::fromVariantMap(const QVariantMap& variantMap)
{
    WidgetAction::fromVariantMap(variantMap);
    _dataOptionsHolder.getPointDatasetAction().fromParentVariantMap(variantMap);
    _dataOptionsHolder.getClusterDatasetAction().fromParentVariantMap(variantMap);
    _computationOptionsHolder.getDimensionPickerAction().fromParentVariantMap(variantMap);

    _chartOptionsHolder.getLegendFontsizeAction().fromParentVariantMap(variantMap);
    _chartOptionsHolder.getRoundedBarsAction().fromParentVariantMap(variantMap);
    _chartOptionsHolder.getStackdirectionAction().fromParentVariantMap(variantMap);
    _chartOptionsHolder.getBarWidthAction().fromParentVariantMap(variantMap);
    _chartOptionsHolder.getBarCornerRadiusAction().fromParentVariantMap(variantMap);
    _chartOptionsHolder.getShowValuesOnSegmentsAction().fromParentVariantMap(variantMap);
    _chartOptionsHolder.getShowAxesAction().fromParentVariantMap(variantMap);
    _chartOptionsHolder.getAxesFontsizeAction().fromParentVariantMap(variantMap);
    _chartOptionsHolder.getShowGridAction().fromParentVariantMap(variantMap);
    _chartOptionsHolder.getHighlightColorAction().fromParentVariantMap(variantMap);

}

QVariantMap SettingsAction::toVariantMap() const
{
    QVariantMap variantMap = WidgetAction::toVariantMap();
    _dataOptionsHolder.getPointDatasetAction().insertIntoVariantMap(variantMap);
    _dataOptionsHolder.getClusterDatasetAction().insertIntoVariantMap(variantMap);
    _computationOptionsHolder.getDimensionPickerAction().insertIntoVariantMap(variantMap);

    _chartOptionsHolder.getLegendFontsizeAction().insertIntoVariantMap(variantMap);
    _chartOptionsHolder.getRoundedBarsAction().insertIntoVariantMap(variantMap);
    _chartOptionsHolder.getStackdirectionAction().insertIntoVariantMap(variantMap);
    _chartOptionsHolder.getBarWidthAction().insertIntoVariantMap(variantMap);
    _chartOptionsHolder.getBarCornerRadiusAction().insertIntoVariantMap(variantMap);
    _chartOptionsHolder.getShowValuesOnSegmentsAction().insertIntoVariantMap(variantMap);
    _chartOptionsHolder.getShowAxesAction().insertIntoVariantMap(variantMap);
    _chartOptionsHolder.getAxesFontsizeAction().insertIntoVariantMap(variantMap);
    _chartOptionsHolder.getShowGridAction().insertIntoVariantMap(variantMap);
    _chartOptionsHolder.getHighlightColorAction().insertIntoVariantMap(variantMap);

    return variantMap;
}

#pragma once

#include <actions/WidgetAction.h>
#include <actions/IntegralAction.h>
#include <actions/OptionAction.h>
#include <actions/OptionsAction.h>
#include <actions/VariantAction.h>
#include "ClusterData/ClusterData.h"
#include "PointData/PointData.h"
#include "actions/DatasetPickerAction.h"
#include <PointData/DimensionPickerAction.h>
#include "event/EventListener.h"
#include "actions/Actions.h"
#include "Plugin.h"
#include "DataHierarchyItem.h"
#include "Set.h"
#include <AnalysisPlugin.h>
#include <memory>
#include <algorithm>
#include <QDebug>
#include <QLabel>
#include <QComboBox>
#include <QGroupBox>
#include <QPushButton>
#include <QGridLayout>
#include <QFormLayout>
#include <QString>
#include <string>
#include <QRadioButton>
#include <event/Event.h>
#include <actions/ColorMap1DAction.h>
#include <set>
#include <actions/HorizontalToolbarAction.h>
#include <actions/VerticalToolbarAction.h>
#include "QStatusBar"
#include <./actions/ToggleAction.h>

using namespace mv::gui;
class QMenu;
class ATACControllerViewPlugin;

namespace mv
{
    class CoreInterface;
}

class SettingsAction : public WidgetAction
{
public:
    class ChartOptionsHolder : public VerticalGroupAction
    {
    public:
        ChartOptionsHolder(SettingsAction& settingsAction);

        const IntegralAction& getLegendFontsizeAction() const { return _legendFontsizeAction; }
        IntegralAction& getLegendFontsizeAction() { return _legendFontsizeAction; }
        const ToggleAction& getRoundedBarsAction() const { return _roundedBarsAction; }
        ToggleAction& getRoundedBarsAction() { return _roundedBarsAction; }
        const OptionAction& getStackdirectionAction() const { return _stackdirectionAction; }
        OptionAction& getStackdirectionAction() { return _stackdirectionAction; }
        const IntegralAction& getBarWidthAction() const { return _barWidthAction; }
        IntegralAction& getBarWidthAction() { return _barWidthAction; }
        const IntegralAction& getBarCornerRadiusAction() const { return _barCornerRadiusAction; }
        IntegralAction& getBarCornerRadiusAction() { return _barCornerRadiusAction; }
        const ToggleAction& getShowValuesOnSegmentsAction() const { return _showValuesOnSegmentsAction; }
        ToggleAction& getShowValuesOnSegmentsAction() { return _showValuesOnSegmentsAction; }
        const ToggleAction& getShowAxesAction() const { return _showAxesAction; }
        ToggleAction& getShowAxesAction() { return _showAxesAction; }
        const IntegralAction& getAxesFontsizeAction() const { return _axesFontsizeAction; }
        IntegralAction& getAxesFontsizeAction() { return _axesFontsizeAction; }
        const ToggleAction& getShowGridAction() const { return _showGridAction; }
        ToggleAction& getShowGridAction() { return _showGridAction; }
        const ColorAction& getHighlightColorAction() const { return _highlightColorAction; }
        ColorAction& getHighlightColorAction() { return _highlightColorAction; }



    protected:
        SettingsAction& _settingsOptions;

        IntegralAction   _legendFontsizeAction;
        ToggleAction     _roundedBarsAction;
        IntegralAction   _barWidthAction;
        IntegralAction   _barCornerRadiusAction;
        OptionAction     _stackdirectionAction;
        ToggleAction     _showValuesOnSegmentsAction;
        ToggleAction     _showAxesAction;
        IntegralAction   _axesFontsizeAction;
        ToggleAction     _showGridAction;
        ColorAction      _highlightColorAction;

    };

    class DataOptionsHolder : public VerticalGroupAction
    {
    public:
        DataOptionsHolder(SettingsAction& settingsAction);
        const DatasetPickerAction& getClusterDatasetAction() const { return _clusterDatasetAction; }
        DatasetPickerAction& getClusterDatasetAction() { return _clusterDatasetAction; }

        const DatasetPickerAction& getPointDatasetAction() const { return _pointDatasetAction; }
        DatasetPickerAction& getPointDatasetAction() { return _pointDatasetAction; }

    protected:
        SettingsAction& _settingsOptions;
        DatasetPickerAction     _clusterDatasetAction;
        DatasetPickerAction     _pointDatasetAction;
    };

    class ComputationOptionsHolder : public HorizontalGroupAction
    {
    public:
        ComputationOptionsHolder(SettingsAction& settingsAction);

        const DimensionPickerAction& getDimensionPickerAction() const { return _dimensionPickerAction; }
        DimensionPickerAction& getDimensionPickerAction() { return _dimensionPickerAction; }

    protected:
        SettingsAction& _settingsOptions;
        DimensionPickerAction   _dimensionPickerAction;
    };

public:
    SettingsAction(ATACControllerViewPlugin& ATACControllerViewPlugin);

    ChartOptionsHolder& getChartOptionsHolder() { return _chartOptionsHolder; }
    ComputationOptionsHolder& getComputationOptionsHolder() { return _computationOptionsHolder; }
    DataOptionsHolder& getDataOptionsHolder() { return _dataOptionsHolder; }

public:
    void fromVariantMap(const QVariantMap& variantMap) override;
    QVariantMap toVariantMap() const override;

protected:
    ATACControllerViewPlugin& _viewerPlugin;
    mv::CoreInterface* _core;
    ChartOptionsHolder _chartOptionsHolder;
    ComputationOptionsHolder _computationOptionsHolder;
    DataOptionsHolder _dataOptionsHolder;

    friend class ChannelAction;
};

%.eplug.in: %.eplug.xml
	LC_ALL=C $(INTLTOOL_MERGE) -x -u /tmp $< $@

%.eplug: %.eplug.in
	sed -e "s%+PLUGIN_INSTALL_DIR+%$(PLUGIN_INSTALL_DIR)%" \
	-e "s%+GETTEXT_PACKAGE+%$(GETTEXT_PACKAGE)%" \
	-e "s%+LOCALEDIR+%$(LOCALEDIR)%" \
	-e "s%+ICON_DIR+%$(ICON_DIR)%" \
	-e "s%+VERSION+%$(VERSION)%" \
	$< > $@

plugindir = $(PLUGIN_INSTALL_DIR)
plugin_DATA = org-gnome-evolution-on.eplug

gsettings_SCHEMAS = \
	org.gnome.evolution.plugin.evolution-on.gschema.xml

@INTLTOOL_XML_NOMERGE_RULE@

@GSETTINGS_RULES@

convertdir = $(datadir)/GConf/gsettings
convert_DATA = evolution-on.convert

EXTRA_DIST = \
	org-gnome-evolution-on.eplug.xml \
	$(convert_DATA) \
	$(gsettings_SCHEMAS:.xml=.xml.in)

BUILT_SOURCES = org-gnome-evolution-on.eplug

CLEANFILES = $(BUILT_SOURCES)

DISTCLEANFILES = $(gsettings_SCHEMAS)

# Tests for gama-g3-iter (run by 'make check')

EXTRA_DIST = CMakeLists.txt

TESTS = gama-g3-iter.sh

SUBDIRS = input src

INPUT_FILES = demo-g3-03

ITER_SRC     = $(srcdir)/src
ITER_INPUT   = $(srcdir)/input
ITER_RESULTS = results/$(PACKAGE_VERSION)
ITER_OTHERS  = Makefile $(ITER_RESULTS)

do_subst = sed -e 's,[@]top_builddir[@],$(top_builddir),g' \
               -e 's,[@]PACKAGE_VERSION[@],$(PACKAGE_VERSION),g' \
               -e 's,[@]INPUT_FILES[@],$(INPUT_FILES),g' \
               -e 's,[@]ITER_INPUT[@],$(ITER_INPUT),g' \
               -e 's,[@]ITER_RESULTS[@],$(ITER_RESULTS),g'

clean-local: clean-local-check
.PHONY: clean-local-check
clean-local-check:
	-rm -rf $(ITER_RESULTS) $(TESTS)

$(ITER_RESULTS):
	mkdir -p $(ITER_RESULTS)

gama-g3-iter.sh: $(ITER_SRC)/gama-g3-iter.in $(ITER_OTHERS)
	@$(do_subst) < $(ITER_SRC)/gama-g3-iter.in > gama-g3-iter.sh
	@chmod +x gama-g3-iter.sh

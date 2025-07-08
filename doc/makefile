include ../makefile.inc

doc:
	mkdir -p ../output/xml/
	mkdir -p ./html/
	amxo-cg -Gxml,../output/xml ../odl/usp_discovery.odl
	amxo-xml-to -x html -o output-dir=./html/ -o title="Example Data Model" -o version=$(VERSION) -o sub-title="usp_discovery" ../output/xml/*.xml

clean:
	rm -rf ./html/

.PHONY: doc clean

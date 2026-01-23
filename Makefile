.PHONY: kaji
kaji:
	nvim qmk_firmware/keyboards/keyball/keyball39/keymaps/koei_kaji

.PHONY: compile
compile:
	cd ../qmk/ && qmk compile -km koei_kaji -kb keyball/keyball39 && open .

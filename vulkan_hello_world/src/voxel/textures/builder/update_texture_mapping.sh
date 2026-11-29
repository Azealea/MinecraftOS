#!/bin/sh

ASSET_DIR="../../../../assets"
ASSET_SUBDIR="/block_textures/"
NAME="base_texture_enum"
HEADER="$NAME.h"
SOURCE="$NAME.c"

# ========= HEADER
echo "// auto-generated from $(basename $ASSET_DIR)$ASSET_SUBDIR the $(date +%Y-%m-%d)" > $HEADER
echo "#pragma once" >> $HEADER
echo "" >> $HEADER

echo -e "enum BaseTexture\n{" >> $HEADER

COUNT=0
for file in "$ASSET_DIR$ASSET_SUBDIR"*.PNG; do
    base=$(basename "$file" .PNG)
    enum_name="TEX_$(echo "$base" | tr '[:lower:]' '[:upper:]' | sed 's/[^A-Z0-9_]/_/g')"
    echo "    $enum_name," >> $HEADER
    COUNT=$((COUNT + 1))
done

echo "};" >> $HEADER
echo "" >> $HEADER
echo "#define TEXTURE_COUNT $COUNT" >> $HEADER
echo "" >> $HEADER

echo "extern const char* TexturePaths[TEXTURE_COUNT];" >> $HEADER

# ========= SOURCE
echo "// auto-generated from $(basename $ASSET_DIR)$ASSET_SUBDIR the $(date +%Y-%m-%d)" > $SOURCE
echo "#include \"$HEADER\"" >> $SOURCE
echo "" >> $SOURCE

echo "// clang-format off" >> $SOURCE
echo "const char* TexturePaths[TEXTURE_COUNT] = {" >> $SOURCE

for file in "$ASSET_DIR$ASSET_SUBDIR"*.PNG; do
    base=$(basename "$file" .PNG)
    enum_name="TEX_$(echo "$base" | tr '[:lower:]' '[:upper:]' | sed 's/[^A-Z0-9_]/_/g')"
	echo "    [$enum_name] = ASSET_DIR \"$ASSET_SUBDIR$(basename $file)\"," >> $SOURCE
done

echo "};" >> $SOURCE

echo "Generated $HEADER and $SOURCE with $COUNT texture(s)"

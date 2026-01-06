TARGET = graph_explorer
BUILD_DIR = build
#export DATASET_PATH = ./datasets/wiki-Vote.txt
export DATASET_PATH = ./datasets/soc-Epinions1.txt
all: $(BUILD_DIR)
	cd $(BUILD_DIR) && cmake .. && cmake --build . -j && cd ..

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)
run:
	./$(BUILD_DIR)/$(TARGET)
clean:
	rm -rf $(BUILD_DIR)
